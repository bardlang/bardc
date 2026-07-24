/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** RedeclaredSymbolException class
*/

#include "RedeclaredSymbolException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::RedeclaredSymbolException::RedeclaredSymbolException(const Lexing::Token& symbol)
    : CompilerException(symbol.source)
{
    m_Message
        .append("redeclared symbol '")
        .append(symbol.lexeme)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
