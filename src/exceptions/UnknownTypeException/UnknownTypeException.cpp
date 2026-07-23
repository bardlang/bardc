/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnknownTypeException class
*/

#include "UnknownTypeException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::UnknownTypeException::UnknownTypeException(const Lexing::Token& symbol)
    : CompilerException(symbol.source)
{
    m_Message
        .append("unknown type '")
        .append(symbol.lexeme)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
