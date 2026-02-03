/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** VariableAssignmentNode
*/

#include "VariableAssignmentNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::VariableAssignmentNode::VariableAssignmentNode(const Lexing::Token& type, const Lexing::Token& id, NodePtr&& init)
    : m_Type(type)
    , m_Identifier(id)
    , m_InitValue(std::move(init))
{

}
