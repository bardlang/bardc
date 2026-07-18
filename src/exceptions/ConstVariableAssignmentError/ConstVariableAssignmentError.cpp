/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** ConstVariableAssignmentError
*/

#include "ConstVariableAssignmentError.hpp"
#include <Bardlang/lexing.hpp>
#include <sstream>


Bardlang::Exceptions::ConstVariableAssignmentError::ConstVariableAssignmentError(const Lexing::Token& variable)
    : CompileError(generateMessage(variable))
{

}

std::string Bardlang::Exceptions::ConstVariableAssignmentError::generateMessage(const Lexing::Token& variable)
{
    std::ostringstream msg;

    msg << "can't assign to constant valued identifier "
        << '"' << variable.lexeme << '"' << ' '
        << '('
        << "ln. " << variable.line << ", "
        << "col. " << variable.col
        << ')';

    return msg.str();
}
