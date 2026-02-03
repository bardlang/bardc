/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousFloatingDotException class
*/

#include "AmbiguousFloatingDotException.hpp"


static std::string generateMessage(std::size_t line, std::size_t col)
{
    std::string msg = "ambiguous dot for floating-point literal ";
    msg.append("(ln. " + std::to_string(line) + ", col. " + std::to_string(col) + ")");

    return msg;
}


Bardlang::Exceptions::AmbiguousFloatingDotException::AmbiguousFloatingDotException(std::size_t line, std::size_t col)
    : LexerException(generateMessage(line, col))
{

}
