/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Parser class
*/

#include "Parser.hpp"
#include <Bardlang/exceptions.hpp>
#include <Bardlang/parsing.hpp>
#include <Bardlang/utils.hpp>
#include <algorithm>


Bardlang::Parsing::Parser::Parser(Lexing::ITokenStream& input, Utils::ErrorContainer& errors)
    : m_TokenStream(&input)
    , m_Current()
    , m_Lookahead()
    , m_Errors(errors)
{
    m_Current = m_TokenStream->read();

    for (auto& slot : m_Lookahead) {
        slot = m_TokenStream->read();
    }
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parse()
{
    auto result = parseProgram();

    applyTypePass(result);
    applyAmbiguityResolverPass(result);

    return result;
}

/* ----------------------------- Parser Passes ---------------------------- */

/**
 * Applies the type pass to the
 * given AST.
 *
 * This pass is responsible for placing
 * all type definitions at the beginning
 * of the AST.
 */
void Bardlang::Parsing::Parser::applyTypePass(Nodes::NodePtr& node)
{

}

/**
 * Applies the ambiguity resolver pass
 * to the given AST.
 *
 * This pass is responsible for resolving
 * ambiguities that arise from a lack of
 * knowledge about the defined types
 * during initial parsing.
 */
void Bardlang::Parsing::Parser::applyAmbiguityResolverPass(Nodes::NodePtr& ast)
{
    Passes::AmbiguityResolver resolver;

    // TODO: retrieve these from somewhere
    resolver.registerType("bool");
    resolver.registerType("char");
    resolver.registerType("float32");
    resolver.registerType("float64");
    resolver.registerType("int32");
    resolver.registerType("int64");
    resolver.registerType("uint32");
    resolver.registerType("uint64");
    resolver.registerType("void");

    resolver.apply(ast);
}


/* -------------------------------- Grammar ------------------------------- */

/**
 * Parses a program.
 *
 * Grammar:
 * program := [ ";"* <stmt> ]*
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseProgram()
{
    return parseStatementGroup(Lexing::TokenType::END);
}

/**
 * Parses a statement.
 *
 * Grammar:
 * stmt :=
 *      | <function def>
 *      | <var decl>
 *      | <var assign>
 *      | "{" [ ";"* <stmt> ]* "}"
 *      | <expr> ";"
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseStatement()
{
    switch (m_Current.type) {
        case Lexing::TokenType::LBRACE: {
            advance();  // skip "{"
            Nodes::NodePtr block = parseStatementGroup(Lexing::TokenType::RBRACE);
            advance();  // skip "}"

            return block;
        }

        case Lexing::TokenType::SYMBOL: {
            if (matchNext(Lexing::TokenType::ASSIGN))
                return parseVariableAssignment();

            if (matchNext(Lexing::TokenType::OP_MUL))
                return parseAmbiguousDeclaration();

            if (!matchNext(Lexing::TokenType::SYMBOL))
                return parseExpression();

            // unambiguous
            return match(2, Lexing::TokenType::LPAREN)
                ? parseFunctionDefinition()
                : parseVariableDeclaration();
        }

        default: {
            auto expression = parseExpression();
            matchErr(Lexing::TokenType::SEMICOLON);
            advance();
            return expression;
        }
    }
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseExpression()
{
    return parseComparisonOperation();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseComparisonOperation()
{
    return parseBinaryOperation(
        [&](){ return parseBooleanOperation(); },
        {
            Lexing::TokenType::OP_EQUALS, Lexing::TokenType::OP_NEQUALS,
            Lexing::TokenType::OP_LT, Lexing::TokenType::OP_LT_EQ,
            Lexing::TokenType::OP_GT, Lexing::TokenType::OP_GT_EQ,
        }
    );
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseBooleanOperation()
{
    return parseTerm();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseTerm()
{
    return parseBinaryOperation(
        [&](){ return parseFactor(); },
        { Lexing::TokenType::OP_ADD, Lexing::TokenType::OP_SUB }
    );
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseFactor()
{
    return parseBinaryOperation(
        [&](){ return parseUnaryOperation(); },
        { Lexing::TokenType::OP_MUL, Lexing::TokenType::OP_DIV, Lexing::TokenType::OP_MOD }
    );
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseUnaryOperation()
{
    switch (m_Current.type) {
        case Lexing::TokenType::OP_MUL:
        case Lexing::TokenType::OP_ADD:
        case Lexing::TokenType::OP_SUB:
        case Lexing::TokenType::OP_NOT: {
            Lexing::Token op = m_Current;
            advance();

            Nodes::NodePtr value = parseUnaryOperation();
            return Nodes::makeNodePtr<Nodes::UnaryOperationNode>(op, std::move(value));
        }

        default: return parseAtom();
    }
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseAtom()
{
    return parseAtom(parseSubAtom());
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseAtom(Nodes::NodePtr&& atom)
{
    switch (m_Current.type) {
        case Lexing::TokenType::LPAREN: {
            Nodes::NodePtr fncCall = parseFunctionCall(std::move(atom));
            return parseAtom(std::move(fncCall));
        }

        default: return atom;
    }
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseSubAtom()
{
    switch (m_Current.type) {
        case Lexing::TokenType::STRING_LITERAL: return makeSubAtom<Nodes::StringLiteralNode>();
        case Lexing::TokenType::INTEGER_LITERAL: return makeSubAtom<Nodes::IntegerLiteralNode>();
        case Lexing::TokenType::FLOAT_LITERAL: return makeSubAtom<Nodes::FloatLiteralNode>();
        case Lexing::TokenType::SYMBOL: return makeSubAtom<Nodes::VariableAccessNode>();
        case Lexing::TokenType::LPAREN: {
            advance();
            Nodes::NodePtr expr = parseExpression();

            matchErr(Lexing::TokenType::RPAREN);
            advance();

            return expr;
        }

        default: throw Exceptions::SyntaxError(m_Current);
    }
}

/* ---------------------------- Implementation ---------------------------- */

/**
 * Parses a type.
 *
 * Grammar:
 * [<type attribute>]* identifier ['*']*
 *
 * Example:
 * const MyType***
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseType()
{
    // TODO: type attributes

    matchErr(Lexing::TokenType::SYMBOL);
    Nodes::NodePtr type = Nodes::makeNodePtr<Nodes::TypeNode>(m_Current);
    advance();

    // pointer type
    while (match(Lexing::TokenType::OP_MUL)) {
        type = Nodes::makeNodePtr<Nodes::PointerTypeNode>(std::move(type), m_Current);
        advance();
    }

    return type;
}

/**
 * Parses the special case where the parser
 * can't determine if the current statement
 * is a variable declaration, a multiplication,
 * or a function definition.
 *
 * Since the parser - at this point - has no
 * information about the available types,
 * the parser can't differentiate between
 * these 3:
 *
 * 1. `a * b`             (multiplication)
 * 2. `int * var`         (variable declaration)
 * 3. `int * name(int a)` (function definition)
 *
 * Note:
 * The reason the parser can't check for
 * the left parenthesis of the function
 * definition, is that the parser has limited
 * lookahead. The type may have more than a single
 * asterisk token (e.g. `int***** fnc(char c)`), in
 * which case it can't go as far as the parenthesis
 * without losing tokens.
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseAmbiguousDeclaration()
{
    auto nodeptr = Nodes::makeNodePtr<Nodes::AmbiguousSymbolStatementNode>(m_Errors);
    auto& node = std::get<Nodes::AmbiguousSymbolStatementNode>(*nodeptr);

    node.pushToken(m_Current);
    while (m_Current.type != Lexing::TokenType::SEMICOLON && m_Current.type != Lexing::TokenType::END) {
        advance();
        node.pushToken(m_Current);
    }

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return nodeptr;
}

/**
 * Parses a sequence of statements until
 * the given end token type is reached.
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseStatementGroup(Lexing::TokenType endCondition)
{
    Nodes::NodePtr node = Nodes::makeNodePtr<Nodes::ContainerNode>();
    Nodes::ContainerNode& programNodes = std::get<Nodes::ContainerNode>(*node);

    while (true) {
        skipSemicolons();
        if (match(endCondition))
            break;

        if (eof())
            throw Exceptions::SyntaxError(m_Current, endCondition);

        try {
            programNodes.pushNode(parseStatement());
        } catch (const Exceptions::RecoverableException& err) {
            m_Errors.emitError();
            skipToNextStatement();
        }
    }

    return node;
}

/**
 * Parses a binary operation.
 *
 * Grammar:
 * <operand> [<operator> <operand>]*
 *
 * Example:
 * 5 + 3
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseBinaryOperation(std::function<Nodes::NodePtr()> parseOperand, const std::vector<Lexing::TokenType>& allowedOps)
{
    Nodes::NodePtr lhs = parseOperand();

    while (matchAny(allowedOps)) {
        Lexing::Token op = m_Current;
        advance();

        Nodes::NodePtr rhs = parseOperand();
        lhs = Nodes::makeNodePtr<Nodes::BinaryOperationNode>(op, std::move(lhs), std::move(rhs));
    }

    return lhs;
}

/**
 * Parses variable assignment.
 *
 * Grammar:
 * <symbol> "=" <expr> ";"
 *
 * Example:
 * text = "Hello, World!";
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseVariableAssignment()
{
    Lexing::Token identifier = m_Current;
    advance();

    matchErr(Lexing::TokenType::ASSIGN);
    advance();

    Nodes::NodePtr newValue = parseExpression();

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return Nodes::makeNodePtr<Nodes::VariableAssignmentNode>(identifier, std::move(newValue));
}

/**
 * Parses a variable declaration.
 *
 * Grammar:
 * <symbol> <symbol> ["=" <expr>] ";"
 *
 * Examples:
 * string text = "Hello, World!";
 * string text2;
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseVariableDeclaration()
{
    Nodes::NodePtr type = parseType();

    Lexing::Token identifier = m_Current;
    advance();

    if (!match(Lexing::TokenType::ASSIGN)) {
        matchErr(Lexing::TokenType::SEMICOLON);
        advance();
        return Nodes::makeNodePtr<Nodes::VariableDeclarationNode>(std::move(type), identifier);
    }
    advance();

    Nodes::NodePtr initValue = parseExpression();

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return Nodes::makeNodePtr<Nodes::VariableDeclarationNode>(std::move(type), identifier, std::move(initValue));
}

/**
 * Parses a function definition.
 *
 * Grammar:
 * params := <symbol> <symbol> "," <params>
 *        |  <symbol> <symbol>
 *
 * fnc def := <symbol> <symbol> "(" <params>? ")" "{" [";"* <stmt>]* "}"
 *
 * Example:
 * int main() { return 5; }
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseFunctionDefinition()
{
    Lexing::Token type = m_Current;
    advance();

    Lexing::Token name = m_Current;
    advance();

    matchErr(Lexing::TokenType::LPAREN);
    advance();

    // TODO: parse params

    matchErr(Lexing::TokenType::RPAREN);
    advance();

    matchErr(Lexing::TokenType::LBRACE);
    advance();  // skip '{'
    Nodes::NodePtr body = parseStatementGroup(Lexing::TokenType::RBRACE);
    advance();  // skip '}'

    return Nodes::makeNodePtr<Nodes::FunctionDefinitionNode>(
        type, name, std::vector<Nodes::FunctionDefinitionNode::FunctionParameter>(), std::move(body)
    );
}

/**
 * Parses a function call.
 *
 * Grammar:
 * args := <expr> "," <args>
 *      |  <expr>
 * fnc call := <atom> "(" <args>? ")"
 */
Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseFunctionCall(Nodes::NodePtr&& fnc)
{
    matchErr(Lexing::TokenType::LPAREN);
    advance();

    std::vector<Nodes::NodePtr> args;

    if (!match(Lexing::TokenType::RPAREN)) {
        args.push_back(parseExpression());
    }

    while (match(Lexing::TokenType::COMMA)) {
        advance();
        args.push_back(parseExpression());
    }

    matchErr(Lexing::TokenType::RPAREN);
    advance();

    return Nodes::makeNodePtr<Nodes::FunctionCallNode>(
        std::move(fnc), std::move(args)
    );
}

/* ----------------------------- Parser Utils ----------------------------- */

/**
 * Advances the parser to the
 * next token, automatically
 * deleting upcoming statements
 * that contain faulty tokens.
 */
void Bardlang::Parsing::Parser::advance()
{
    try {
        advanceUnsafe();
    } catch (const Exceptions::RecoverableException& err) {
        m_Errors.emitError();
        skipLookaheadToNextStatement();
    }
}

/**
 * Advances the parser to the next
 * token, without dealing with lexer
 * exceptions.
 * Only call this function if you know
 * what you're doing.
 */
void Bardlang::Parsing::Parser::advanceUnsafe()
{
    m_Current = m_Lookahead[0];

    for (std::size_t i = 0; i < m_Lookahead.size() - 1; i++) {
        m_Lookahead[i] = m_Lookahead[i + 1];
    }

    m_Lookahead.back() = m_TokenStream->read();
}

/**
 * Skips the current token to the next ';' or EOF token.
 * This function is intended to be used
 * when the parser throws a recoverable exception,
 * in which case it should be assumed the current
 * statement is garbage and will emit more errors
 * (that may not be relevant).
 */
void Bardlang::Parsing::Parser::skipToNextStatement()
{
    while (m_Current.type != Lexing::TokenType::SEMICOLON && m_Current.type != Lexing::TokenType::END) {
        try {
            advanceUnsafe();
        } catch (const Exceptions::RecoverableException& err) {}
    }
}

/**
 * Skips to the next ';' or EOF token.
 * This function is intended to be used
 * when the lexer throws a recoverable exception,
 * in which case it should be assumed the current
 * statement is garbage and will emit more errors
 * (that may not be relevant).
 */
void Bardlang::Parsing::Parser::skipLookaheadToNextStatement()
{
    // This function is called when the token at
    // m_Lookahead.back() is erroneous. We wish
    // to completely remove the statement in which
    // the erroneous token appears in.
    std::array<Lexing::Token, LOOKAHEAD + 1> currentState;
    currentState[0] = m_Current;
    std::copy(m_Lookahead.begin(), m_Lookahead.end(), currentState.data() + 1);

    ssize_t statementStart = LOOKAHEAD - 1;
    while (statementStart >= 0 && currentState[statementStart].type != Lexing::TokenType::SEMICOLON)
        statementStart--;

    // everything from m_Current to m_Lookahead.back()
    // is part of erroneous statement, so replace everything
    if (statementStart < 0)
        return skipToNextStatement();

    // All tokens from m_Current to
    // m_Lookahead[statementStart - 1]
    // are good, so replace everything
    // from m_Lookahead[statementStart]
    // to m_Lookahead.back()
    Lexing::Token* newStmt = &m_Lookahead[statementStart];

    while (newStmt->type != Lexing::TokenType::SEMICOLON && newStmt->type != Lexing::TokenType::END) {
        // Don't emit error to avoid 50
        // cascading errors from 1 mistake
        try {
            advanceUnsafe();
        } catch (const Exceptions::RecoverableException& err) {}
    }

    // Restore the good tokens so they
    // aren't lost
    m_Current = currentState[0];
    if (statementStart != 0)
        std::copy(currentState.data() + 1, currentState.data() + statementStart, m_Lookahead.begin());
}


/**
 * Determines if the token at the specified
 * lookahead matches the expected token.
 *
 * Returns `true` if they match and `false`
 * if not.
 */
bool Bardlang::Parsing::Parser::match(std::size_t offset, Lexing::TokenType expected) const
{
    return offset > 0
        ? m_Lookahead[offset - 1].type == expected
        : m_Current.type == expected;
}

/**
 * Matches any of the specified token
 * types, returning true if the current
 * token matches any of the specified tokens,
 * and false otherwise.
 */
bool Bardlang::Parsing::Parser::matchAny(const std::vector<Lexing::TokenType>& expectedTypes) const
{
    auto endIter = expectedTypes.end();

    return std::find(
        expectedTypes.begin(),
        endIter,
        m_Current.type
    ) != endIter;
}

/**
 * Checks the current token to
 * see if it matches the expected
 * token type.
 *
 * If the token type matches the expected
 * type, this does nothing.
 *
 * Otherwise, an exception is thrown.
 */
void Bardlang::Parsing::Parser::matchErr(Lexing::TokenType expected)
{
    if (match(expected))
        return;

    throw Exceptions::SyntaxError(m_Current, expected);
}

/**
 * Skips all subsequent semicolon
 * tokens.
 */
void Bardlang::Parsing::Parser::skipSemicolons()
{
    while (m_Current.type == Lexing::TokenType::SEMICOLON) {
        advance();
    }
}
