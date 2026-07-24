/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnmatchedQuotesException
*/

#include "UnmatchedQuotesException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::UnmatchedQuotesException::UnmatchedQuotesException(Utils::SourceInfo source)
    : LexerException(source)
{
    m_Message
        .append("unmatched quotes '\"' (")
        .append(ERROR_CODE)
        .append(")");
}
