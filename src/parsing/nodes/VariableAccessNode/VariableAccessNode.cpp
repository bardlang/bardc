/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** VariableAccessNode
*/

#include "VariableAccessNode.hpp"


Bardlang::Parsing::Nodes::VariableAccessNode::VariableAccessNode(const Lexing::Token& identifier)
    : m_Identifier(identifier)
{

}
