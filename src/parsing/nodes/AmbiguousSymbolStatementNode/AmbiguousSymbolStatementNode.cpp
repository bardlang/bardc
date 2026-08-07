/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousSymbolStatementNode
*/

#include "AmbiguousSymbolStatementNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode::AmbiguousSymbolStatementNode()
    : m_Statement()
{

}

auto Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode::resolveAsDeclaration() const -> VariableDeclarationNode
{
    return VariableDeclarationNode(
        makeNodePtr<PointerTypeNode>(makeNodePtr<TypeNode>(m_Type), m_Operator),
        m_Identifier
    );
}

auto Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode::resolveAsOperation() const -> BinaryOperationNode
{
    return BinaryOperationNode(
        m_Operator,
        makeNodePtr<VariableAccessNode>(m_Type),
        makeNodePtr<VariableAccessNode>(m_Identifier)
    );
}
