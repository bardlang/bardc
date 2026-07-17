/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** VariableDeclarationNode
*/

#include "VariableDeclarationNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::VariableDeclarationNode::VariableDeclarationNode(const Lexing::Token& type, const Lexing::Token& id, NodePtr&& init)
    : m_Type(type)
    , m_Identifier(id)
    , m_InitValue(std::move(init))
{

}
