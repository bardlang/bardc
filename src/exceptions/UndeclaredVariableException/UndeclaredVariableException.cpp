/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UndeclaredVariableException
*/

#include "UndeclaredVariableException.hpp"
#include <Bardlang/lexing.hpp>
#include <sstream>


Bardlang::Exceptions::UndeclaredVariableException::UndeclaredVariableException(const Lexing::Token& token)
    : CompileError(generateMessage(token))
{

}

std::string Bardlang::Exceptions::UndeclaredVariableException::generateMessage(const Lexing::Token& token)
{
    std::stringstream msg;

    msg << "Use of undeclared variable "
        << '"' << token.lexeme << '"' << ' '
        << '('
        << "ln. " << token.line << ", "
        << "col. " << token.col
        << ')';

    return msg.str();
}
