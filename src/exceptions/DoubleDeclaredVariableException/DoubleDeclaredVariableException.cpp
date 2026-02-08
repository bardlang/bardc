/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UndeclaredVariableException
*/

#include "DoubleDeclaredVariableException.hpp"
#include <Bardlang/lexing.hpp>
#include <sstream>


Bardlang::Exceptions::DoubleDeclaredVariableException::DoubleDeclaredVariableException(const Lexing::Token& token)
    : CompileError(generateMessage(token))
{

}

std::string Bardlang::Exceptions::DoubleDeclaredVariableException::generateMessage(const Lexing::Token& token)
{
    std::stringstream msg;

    msg << "Declaration of already declared variable "
        << '"' << token.lexeme << '"' << ' '
        << '('
        << "ln. " << token.line << ", "
        << "col. " << token.col
        << ')';

    return msg.str();
}
