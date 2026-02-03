/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** FloatLiteralNode
*/

#include "FloatLiteralNode.hpp"
#include <string>


Bardlang::Parsing::Nodes::FloatLiteralNode::FloatLiteralNode(const Lexing::Token& token)
    : m_Token(token)
    , m_Value(std::stod(token.lexeme))
{

}
