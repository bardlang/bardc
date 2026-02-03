/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Parser class
*/

#include "Parser.hpp"
#include <Bardlang/parsing.hpp>
#include <Bardlang/exceptions.hpp>


Bardlang::Parsing::Parser::Parser(std::istream& input)
    : m_Lexer(input)
{
    m_Current = m_Lexer.getToken();
    m_Next = m_Lexer.getToken();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parse()
{
    return parseProgram();
}

/* -------------------------------- Grammar ------------------------------- */

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseProgram()
{
    Nodes::NodePtr node = Nodes::makeNodePtr<Nodes::ContainerNode>();
    Nodes::ContainerNode& programNodes = std::get<Nodes::ContainerNode>(*node);

    while (true) {
        skipSemicolons();
        if (eof())
            break;

        programNodes.pushNode(parseStatement());
    }

    return node;
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseStatement()
{
    switch (m_Current.type) {
        case Lexing::TokenType::SYMBOL: return matchNext(Lexing::TokenType::SYMBOL)
            ? parseVariableAssignment()
            : parseExpression();
        default: return parseExpression();
    }
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseExpression()
{
    return parseLogicalOperation();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseLogicalOperation()
{
    return parseTerm();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseTerm()
{
    return parseFactor();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseFactor()
{
    return parseAtom();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseAtom()
{
    return parseSubAtom();
}

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseSubAtom()
{
    switch (m_Current.type) {
        case Lexing::TokenType::STRING_LITERAL: return makeSubAtom<Nodes::StringLiteralNode>();
        case Lexing::TokenType::INTEGER_LITERAL: return makeSubAtom<Nodes::IntegerLiteralNode>();
        case Lexing::TokenType::FLOAT_LITERAL: return makeSubAtom<Nodes::FloatLiteralNode>();
        default: throw Exceptions::SyntaxError::fromToken(m_Current);
    }
}

/* ---------------------------- Implementation ---------------------------- */

Bardlang::Parsing::Nodes::NodePtr Bardlang::Parsing::Parser::parseVariableAssignment()
{
    Lexing::Token type = m_Current;
    advance();

    Lexing::Token identifier = m_Current;
    advance();

    if (!match(Lexing::TokenType::ASSIGN)) {
        return Nodes::makeNodePtr<Nodes::VariableAssignmentNode>(type, identifier);
    }
    advance();

    Nodes::NodePtr initValue = parseExpression();

    matchErr(Lexing::TokenType::SEMICOLON);
    advance();

    return Nodes::makeNodePtr<Nodes::VariableAssignmentNode>(type, identifier, std::move(initValue));
}

/* ----------------------------- Parser Utils ----------------------------- */

/**
 * Advances the parser to the next
 * token.
 */
void Bardlang::Parsing::Parser::advance()
{
    m_Current = m_Next;
    m_Next = m_Lexer.getToken();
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

    throw Exceptions::SyntaxError::fromToken(m_Current, expected);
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
