/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnknownTypeException
*/

#include "UnknownTypeException.hpp"
#include <Bardlang/lexing.hpp>
#include <sstream>


Bardlang::Exceptions::UnknownTypeException::UnknownTypeException(const Lexing::Token& type)
    : BaseException(generateMessage(type))
{

}

std::string Bardlang::Exceptions::UnknownTypeException::generateMessage(const Lexing::Token& type)
{
    std::stringstream msg;

    msg << "Unknown type "
        << '"' << type.lexeme << '"' << ' '
        << '('
        << "ln. " << type.line << ", "
        << "col. " << type.col + 1 - type.lexeme.length()
        << ')';

    return msg.str();
}
