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

Bardlang::Exceptions::UndeclaredVariableException::UndeclaredVariableException(const std::string& name)
    : CompileError(generateMessage(name))
{

}

std::string Bardlang::Exceptions::UndeclaredVariableException::generateMessage(const std::string& name)
{
    std::stringstream msg;

    msg << "Use of undeclared variable "
        << "Declaration of already declared variable "
        << '"' << name << '"';

    return msg.str();
}

std::string Bardlang::Exceptions::UndeclaredVariableException::generateMessage(const Lexing::Token& token)
{
    std::stringstream lineInfo;

    lineInfo << '('
             << "ln. " << token.line << ", "
             << "col. " << token.col
             << ')';

    return generateMessage(token.lexeme) + ' ' + lineInfo.str();
}
