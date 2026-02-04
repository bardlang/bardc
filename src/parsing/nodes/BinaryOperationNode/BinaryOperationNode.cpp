/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** BinaryOperationNode
*/

#include "BinaryOperationNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::BinaryOperationNode::BinaryOperationNode(const Lexing::Token& op, Nodes::NodePtr&& lhs, Nodes::NodePtr&& rhs)
    : m_Operator(op)
    , m_LHS(std::move(lhs))
    , m_RHS(std::move(rhs))
{

}
