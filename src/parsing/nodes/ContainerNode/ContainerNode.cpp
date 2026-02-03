/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** ContainerNode
*/

#include "ContainerNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::ContainerNode::ContainerNode()
    : m_Nodes()
{

}

/**
 * Pushes a new node into the node container.
 *
 * Note:
 * This function is not defined as inline method,
 * as m_Nodes is a vector of types which are incomplete
 * in the header file to avoid circular includes.
 */
void Bardlang::Parsing::Nodes::ContainerNode::pushNode(NodePtr &&node)
{
    m_Nodes.push_back(std::move(node));
}

/**
 * Note:
 * Don't inline. Same reason as for pushNode().
 */
std::vector<Bardlang::Parsing::Nodes::NodePtr>::iterator Bardlang::Parsing::Nodes::ContainerNode::begin()
{
    return m_Nodes.begin();
}

/**
 * Note:
 * Don't inline. Same reason as for pushNode().
 */
std::vector<Bardlang::Parsing::Nodes::NodePtr>::iterator Bardlang::Parsing::Nodes::ContainerNode::end()
{
    return m_Nodes.end();
}

/**
 * Note:
 * Don't inline. Same reason as for pushNode().
 */
std::vector<Bardlang::Parsing::Nodes::NodePtr>::const_iterator Bardlang::Parsing::Nodes::ContainerNode::begin() const
{
    return m_Nodes.begin();
}

/**
 * Note:
 * Don't inline. Same reason as for pushNode().
 */
std::vector<Bardlang::Parsing::Nodes::NodePtr>::const_iterator Bardlang::Parsing::Nodes::ContainerNode::end() const
{
    return m_Nodes.end();
}
