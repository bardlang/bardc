/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IllegalCharacterException
*/

#include "IllegalCharacterException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::IllegalCharacterException::IllegalCharacterException(const Lexing::Token& token)
    : LexerException(token.source)
{
    m_Message
        .append("illegal character '")
        .append(token.lexeme)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
