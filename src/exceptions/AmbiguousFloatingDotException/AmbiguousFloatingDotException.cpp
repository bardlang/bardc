/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousFloatingDotException
*/

#include "AmbiguousFloatingDotException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::AmbiguousFloatingDotException::AmbiguousFloatingDotException(Utils::SourceInfo source)
    : LexerException(source)
{
    m_Message
        .append("ambiguous floating-point '.' (")
        .append(ERROR_CODE)
        .append(")");
}
