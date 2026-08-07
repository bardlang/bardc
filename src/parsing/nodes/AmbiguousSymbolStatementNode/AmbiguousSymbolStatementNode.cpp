/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousSymbolStatementNode
*/

#include "AmbiguousSymbolStatementNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode::AmbiguousSymbolStatementNode(Utils::ErrorContainer& errors)
    : m_ErrorContainer(errors)
    , m_Statement()
{

}

auto Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode::resolveAsDeclaration() const -> NodePtr
{
    Lexing::SpanTokenStream statementTokens(m_Statement);
    Parser parser(statementTokens, m_ErrorContainer);
    return parser.parseVariableDeclaration();
}

auto Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode::resolveAsOperation() const -> NodePtr
{
    Lexing::SpanTokenStream statementTokens(m_Statement);
    Parser parser(statementTokens, m_ErrorContainer);
    return parser.parseExpression();
}
