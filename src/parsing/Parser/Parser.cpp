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
    , m_Types()
    , m_Functions()
    , m_Errors(errors)
{
    m_Current = m_TokenStream->read();

    for (auto& slot : m_Lookahead) {
        slot = m_TokenStream->read();
    }

    m_Types.emplace();  // create the global scope

    m_Types.global().emplace("void", std::make_unique<Types::Void>());
    m_Types.global().emplace("bool", std::make_unique<Types::Bool>());
    m_Types.global().emplace("char", std::make_unique<Types::Char>());
    m_Types.global().emplace("float32", std::make_unique<Types::Float32>());
    m_Types.global().emplace("float64", std::make_unique<Types::Float64>());
    m_Types.global().emplace("int32", std::make_unique<Types::Int32>());
    m_Types.global().emplace("int64", std::make_unique<Types::Int64>());
    m_Types.global().emplace("uint32", std::make_unique<Types::Uint32>());
    m_Types.global().emplace("uint64", std::make_unique<Types::Uint64>());
}

auto Bardlang::Parsing::Parser::parse() -> std::unique_ptr<Nodes::Node>
{
    auto result = parseProgram();

    applyTypeResolverPass(result);
    applyFunctionResolverPass(result);
    applyAmbiguityResolverPass(result);

    return applyNodeProcessingPass(std::move(result));
}

/* ----------------------------- Parser Passes ---------------------------- */

/**
 * Applies the type resolver pass
 * to the given AST.
 *
 * This pass is responsible for resolving
 * types defined in any and all scopes of
 * the program. The resulting types are
 * saved to a scoped map.
 */
void Bardlang::Parsing::Parser::applyTypeResolverPass(RawNode& ast)
{
    Passes::TypeResolver resolver(std::move(m_Types));
    std::visit(resolver, *ast);
    m_Types = std::move(resolver.types());
}

/**
 * Applies the function resolver pass
 * to the given AST.
 *
 * This pass is responsible for resolving
 * functions defined in any and all scopes of
 * the program. The resulting functions are
 * saved to a scoped map.
 */
void Bardlang::Parsing::Parser::applyFunctionResolverPass(RawNode& ast)
{
    Passes::FunctionResolver resolver(std::move(m_Functions), m_Types);
    std::visit(resolver, *ast);
    m_Functions = std::move(resolver.functions());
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
void Bardlang::Parsing::Parser::applyAmbiguityResolverPass(RawNode& ast)
{
    std::visit(Passes::AmbiguityResolver(m_Types, m_Errors), *ast);
}

/**
 * Applies the node processing pass
 * to the given AST.
 *
 * This pass is responsible for converting
 * all nodes of the AST to a higher-level
 * representation (from raw nodes to
 * processed nodes).
 *
 * This is done to make it easier to work
 * with the AST in later stages (less to
 * worry about, and relevant information is
 * more easily accessible).
 */
auto Bardlang::Parsing::Parser::applyNodeProcessingPass(RawNode&& rawAST) -> std::unique_ptr<Nodes::Node>
{
    return std::visit(Passes::NodeProcessor(m_Types, m_Functions), *rawAST);
}


/* -------------------------------- Grammar ------------------------------- */

/**
 * Parses a program.
 *
 * Grammar:
 * program := [ ";"* <stmt> ]*
 */
auto Bardlang::Parsing::Parser::parseProgram() -> RawNode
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
auto Bardlang::Parsing::Parser::parseStatement() -> RawNode
{
    switch (m_Current.type) {
        case Lexing::TokenType::RETURN: return parseReturnStatement();

        case Lexing::TokenType::LBRACE: {
            advance();  // skip "{"
            RawNode block = parseStatementGroup(Lexing::TokenType::RBRACE);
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

auto Bardlang::Parsing::Parser::parseExpression() -> RawNode
{
    return parseComparisonOperation();
}

auto Bardlang::Parsing::Parser::parseComparisonOperation() -> RawNode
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

auto Bardlang::Parsing::Parser::parseBooleanOperation() -> RawNode
{
    return parseTerm();
}

auto Bardlang::Parsing::Parser::parseTerm() -> RawNode
{
    return parseBinaryOperation(
        [&](){ return parseFactor(); },
        { Lexing::TokenType::OP_ADD, Lexing::TokenType::OP_SUB }
    );
}

auto Bardlang::Parsing::Parser::parseFactor() -> RawNode
{
    return parseBinaryOperation(
        [&](){ return parseUnaryOperation(); },
        { Lexing::TokenType::OP_MUL, Lexing::TokenType::OP_DIV, Lexing::TokenType::OP_MOD }
    );
}

auto Bardlang::Parsing::Parser::parseUnaryOperation() -> RawNode
{
    switch (m_Current.type) {
        case Lexing::TokenType::OP_ADD:
        case Lexing::TokenType::OP_SUB:
        case Lexing::TokenType::OP_NOT: {
            Lexing::Token op = m_Current;
            advance();

            RawNode value = parseUnaryOperation();
            return Nodes::makeNodePtr<Nodes::Raw::UnaryOperation>(op, std::move(value));
        }

        default: return parseAtom();
    }
}

auto Bardlang::Parsing::Parser::parseAtom() -> RawNode
{
    return parseAtom(parseSubAtom());
}

auto Bardlang::Parsing::Parser::parseAtom(RawNode&& atom) -> RawNode
{
    switch (m_Current.type) {
        case Lexing::TokenType::LPAREN: {
            RawNode fncCall = parseFunctionCall(std::move(atom));
            return parseAtom(std::move(fncCall));
        }

        default: return atom;
    }
}

auto Bardlang::Parsing::Parser::parseSubAtom() -> RawNode
{
    switch (m_Current.type) {
        case Lexing::TokenType::STRING_LITERAL: return makeSubAtom<Nodes::Raw::StringLiteral>();
        case Lexing::TokenType::INTEGER_LITERAL: return makeSubAtom<Nodes::Raw::Int32Literal>();
        case Lexing::TokenType::FLOAT_LITERAL: return makeSubAtom<Nodes::Raw::Float32Literal>();
        case Lexing::TokenType::SYMBOL: return makeSubAtom<Nodes::Raw::VariableAccess>();
        case Lexing::TokenType::LPAREN: {
            advance();
            RawNode expr = parseExpression();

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
auto Bardlang::Parsing::Parser::parseType() -> RawNode
{
    // TODO: type attributes

    matchErr(Lexing::TokenType::SYMBOL);
    RawNode type = Nodes::makeNodePtr<Nodes::Raw::Type>(m_Current);
    advance();

    // pointer type
    while (match(Lexing::TokenType::OP_MUL)) {
        type = Nodes::makeNodePtr<Nodes::Raw::PointerType>(std::move(type), m_Current);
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
auto Bardlang::Parsing::Parser::parseAmbiguousDeclaration() -> RawNode
{
    auto nodeptr = Nodes::makeNodePtr<Nodes::Raw::AmbiguousSymbolStatement>();
    auto& node = std::get<Nodes::Raw::AmbiguousSymbolStatement>(*nodeptr);

    unsigned int braceDepth = 0;
    std::function<bool()> endCondition = [&](){ return match(Lexing::TokenType::SEMICOLON); };

    node.statement.push_back(m_Current);
    while (!endCondition() && !match(Lexing::TokenType::END)) {
        // If the statement contains the sequence ') {', then it
        // is guaranteed to be a function declaration. As such,
        // the end condition should be '}', not ';' (since scopes
        // don't need to end in ';').
        if (match(0, Lexing::TokenType::RPAREN) && match(1, Lexing::TokenType::LBRACE)) {
            endCondition = [&](){ return match(Lexing::TokenType::RBRACE) && braceDepth == 0; };
        }

        advance();
        node.statement.push_back(m_Current);

        if (match(Lexing::TokenType::LBRACE))
            braceDepth++;
        if (match(Lexing::TokenType::RBRACE))
            braceDepth--;
    }

    if (!endCondition())
        throw Exceptions::SyntaxError(m_Current);
    advance();

    return nodeptr;
}

/**
 * Parses a sequence of statements until
 * the given end token type is reached.
 */
auto Bardlang::Parsing::Parser::parseStatementGroup(Lexing::TokenType endCondition) -> RawNode
{
    RawNode node = Nodes::makeNodePtr<Nodes::Raw::Container>();
    Nodes::Raw::Container& programNodes = std::get<Nodes::Raw::Container>(*node);

    while (true) {
        skipSemicolons();
        if (match(endCondition))
            break;

        if (eof())
            throw Exceptions::SyntaxError(m_Current, endCondition);

        try {
            programNodes.nodes.push_back(parseStatement());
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
auto Bardlang::Parsing::Parser::parseBinaryOperation(std::function<RawNode()> parseOperand, const std::vector<Lexing::TokenType>& allowedOps) -> RawNode
{
    RawNode lhs = parseOperand();

    while (matchAny(allowedOps)) {
        Lexing::Token op = m_Current;
        advance();

        RawNode rhs = parseOperand();
        lhs = Nodes::makeNodePtr<Nodes::Raw::BinaryOperation>(op, std::move(lhs), std::move(rhs));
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
auto Bardlang::Parsing::Parser::parseVariableAssignment() -> RawNode
{
    Lexing::Token identifier = m_Current;
    advance();

    matchErr(Lexing::TokenType::ASSIGN);
    advance();

    RawNode newValue = parseExpression();

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return Nodes::makeNodePtr<Nodes::Raw::VariableAssignment>(identifier, std::move(newValue));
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
auto Bardlang::Parsing::Parser::parseVariableDeclaration() -> RawNode
{
    RawNode type = parseType();

    Lexing::Token identifier = m_Current;
    advance();

    if (!match(Lexing::TokenType::ASSIGN)) {
        matchErr(Lexing::TokenType::SEMICOLON);
        advance();
        return Nodes::makeNodePtr<Nodes::Raw::VariableDeclaration>(std::move(type), identifier, nullptr);
    }
    advance();

    RawNode initValue = parseExpression();

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return Nodes::makeNodePtr<Nodes::Raw::VariableDeclaration>(std::move(type), identifier, std::move(initValue));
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
auto Bardlang::Parsing::Parser::parseFunctionDefinition() -> RawNode
{
    RawNode type = parseType();

    Lexing::Token name = m_Current;
    advance();

    matchErr(Lexing::TokenType::LPAREN);
    advance();

    std::vector<Nodes::Raw::FunctionDefinition::Parameter> params;

    if (!match(Lexing::TokenType::RPAREN)) {
        auto& param = params.emplace_back();
        param.type = parseType();
        param.name = m_Current;
        advance();
    }
    while (match(Lexing::TokenType::COMMA)) {
        advance();
        auto& param = params.emplace_back();
        param.type = parseType();
        param.name = m_Current;
        advance();
    }

    matchErr(Lexing::TokenType::RPAREN);
    advance();

    matchErr(Lexing::TokenType::LBRACE);
    advance();  // skip '{'
    RawNode body = parseStatementGroup(Lexing::TokenType::RBRACE);
    advance();  // skip '}'

    return Nodes::makeNodePtr<Nodes::Raw::FunctionDefinition>(
        std::move(type),
        std::move(name),
        std::move(params),
        std::move(body),
        0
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
auto Bardlang::Parsing::Parser::parseFunctionCall(RawNode&& fnc) -> RawNode
{
    matchErr(Lexing::TokenType::LPAREN);
    advance();

    std::vector<RawNode> args;

    if (!match(Lexing::TokenType::RPAREN)) {
        args.push_back(parseExpression());
    }

    while (match(Lexing::TokenType::COMMA)) {
        advance();
        args.push_back(parseExpression());
    }

    matchErr(Lexing::TokenType::RPAREN);
    advance();

    return Nodes::makeNodePtr<Nodes::Raw::FunctionCall>(
        std::move(fnc), std::move(args)
    );
}

/**
 * Parses a return statement.
 *
 * Grammar:
 * return stmt := "return" [<expr>] ";"
 */
auto Bardlang::Parsing::Parser::parseReturnStatement() -> RawNode
{
    matchErr(Lexing::TokenType::RETURN);
    advance();

    if (match(Lexing::TokenType::SEMICOLON))
        return Nodes::makeNodePtr<Nodes::Raw::Return>(nullptr);

    RawNode node = Nodes::makeNodePtr<Nodes::Raw::Return>(parseExpression());

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return node;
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
    while (match(Lexing::TokenType::SEMICOLON)) {
        advance();
    }
}
