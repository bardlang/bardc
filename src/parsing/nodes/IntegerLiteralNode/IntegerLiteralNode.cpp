/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IntegerLiteralNode
*/

#include "IntegerLiteralNode.hpp"


Bardlang::Parsing::Nodes::IntegerLiteralNode::IntegerLiteralNode(const Lexing::Token& token)
    : m_Token(token)
    , m_Value(std::stoll(token.lexeme))
{

}
