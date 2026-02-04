/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnaryOperationNode
*/

#include "UnaryOperationNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::UnaryOperationNode::UnaryOperationNode(const Lexing::Token& op, Nodes::NodePtr&& value)
    : m_Operator(op)
    , m_Value(std::move(value))
{

}

/**
 * Returns a reference to the operand's
 * value node.
 *
 * Note:
 * Don't inline due to Nodes::Node being an incomplete
 * type that can't get included in header file (circular include)
 */
Bardlang::Parsing::Nodes::Node& Bardlang::Parsing::Nodes::UnaryOperationNode::value()
{
    return *m_Value;
}

/**
 * See description of non-const version
 * of this method.
 */
const Bardlang::Parsing::Nodes::Node& Bardlang::Parsing::Nodes::UnaryOperationNode::value() const
{
    return *m_Value;
}
