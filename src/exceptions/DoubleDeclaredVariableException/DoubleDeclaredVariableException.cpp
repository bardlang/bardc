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

Bardlang::Exceptions::DoubleDeclaredVariableException::DoubleDeclaredVariableException(const std::string& name)
    : CompileError(generateMessage(name))
{

}

std::string Bardlang::Exceptions::DoubleDeclaredVariableException::generateMessage(const std::string& name)
{
    std::ostringstream msg;

    msg << "Declaration of already declared variable "
        << '"' << name << '"';

    return msg.str();
}

std::string Bardlang::Exceptions::DoubleDeclaredVariableException::generateMessage(const Lexing::Token& token)
{
    std::ostringstream lineInfo;

    lineInfo << '('
             << "ln. " << token.line << ", "
             << "col. " << token.col
             << ')';

    return generateMessage(token.lexeme) + ' ' + lineInfo.str();
}
