/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Int32Literal node
*/

#include "Int32Literal.hpp"
#include <string>


std::int32_t Bardlang::Parsing::Nodes::Raw::Int32Literal::value() const
{
    return std::stoi(repr.lexeme);
}
