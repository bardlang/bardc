/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousSymbolStatement node
*/

#include "AmbiguousSymbolStatement.hpp"
#include <Bardlang/parsing.hpp>


bool Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::mayBeFunction() const
{
    std::span<const Lexing::Token> tokens = statement;

    // Assume first token to be type
    tokens = tokens.subspan(1);

    // Since we assume it's a type, remove
    // all tokens associated with the type
    // (which includes asterisks from pointer
    // types).
    while (!tokens.empty() && tokens[0].type == Lexing::TokenType::OP_MUL)
        tokens = tokens.subspan(1);

    // `<identifier> ['*']*` is not a function
    if (tokens.empty())
        return false;

    // current token must be a name if
    // this is a function
    if (tokens[0].type != Lexing::TokenType::SYMBOL)
        return false;
    tokens = tokens.subspan(1);

    if (tokens.empty())
        return false;

    // We have:
    // `<type> <name>`
    // If the subsequent token is a left
    // parenthesis, the statement has to be
    // a function declaration.
    return tokens[0].type == Lexing::TokenType::LPAREN;
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsFunctionDefinition(Utils::ErrorContainer& errors) -> std::unique_ptr<Node>
{
    Lexing::SpanTokenStream statementTokens(statement);
    Parser parser(statementTokens, errors);
    return parser.parseFunctionDefinition();
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsDeclaration(Utils::ErrorContainer& errors) -> std::unique_ptr<Node>
{
    Lexing::SpanTokenStream statementTokens(statement);
    Parser parser(statementTokens, errors);
    return parser.parseVariableDeclaration();
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsOperation(Utils::ErrorContainer& errors) -> std::unique_ptr<Node>
{
    Lexing::SpanTokenStream statementTokens(statement);
    Parser parser(statementTokens, errors);
    return parser.parseExpression();
}
