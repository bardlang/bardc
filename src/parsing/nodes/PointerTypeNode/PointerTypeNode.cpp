/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** PointerTypeNode
*/

#include "PointerTypeNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::PointerTypeNode::PointerTypeNode(NodePtr&& base)
    : m_BaseType(std::move(base))
{

}
