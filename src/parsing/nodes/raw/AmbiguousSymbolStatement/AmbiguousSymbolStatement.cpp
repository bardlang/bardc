/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousSymbolStatement node
*/

#include "AmbiguousSymbolStatement.hpp"
#include <Bardlang/parsing.hpp>


auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsFunctionDefinition(Utils::ErrorContainer& errors) -> std::unique_ptr<Node>
{
    return nullptr;
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsDeclaration(Utils::ErrorContainer& errors) -> std::unique_ptr<Node>
{
    return nullptr;
    // Lexing::SpanTokenStream statementTokens(statement);
    // Parser parser(statementTokens, errors);
    // return parser.parseVariableDeclaration();
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsOperation(Utils::ErrorContainer& errors) -> std::unique_ptr<Node>
{
    return nullptr;
    // Lexing::SpanTokenStream statementTokens(statement);
    // Parser parser(statementTokens, errors);
    // return parser.parseExpression();
}
