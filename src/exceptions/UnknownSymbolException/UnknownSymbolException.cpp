/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnknownSymbolException class
*/

#include "UnknownSymbolException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::UnknownSymbolException::UnknownSymbolException(const Lexing::Token& symbol)
    : CompilerException(symbol.source)
{
    m_Message
        .append("unknown symbol '")
        .append(symbol.lexeme)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
