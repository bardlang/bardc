/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Float32Literal node
*/

#include "Float32Literal.hpp"
#include <string>


float Bardlang::Parsing::Nodes::Raw::Float32Literal::value() const
{
    return std::stod(repr.lexeme);
}
