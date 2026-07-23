/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** SyntaxError class
*/

#include "SyntaxError.hpp"


Bardlang::Exceptions::SyntaxError::SyntaxError(const Lexing::Token& unexpected)
    : RecoverableException(unexpected.source, "parser")
{
    m_Message
        .append("unexpected token '")
        .append(unexpected.lexeme)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}

Bardlang::Exceptions::SyntaxError::SyntaxError(const Lexing::Token& encountered, Lexing::TokenType expected)
    : RecoverableException(encountered.source, "parser")
{
    m_Message
        .append("expected ")
        .append(std::to_string(expected))
        .append(", got '")
        .append(encountered.lexeme)
        .append("' instead (")
        .append(ERROR_CODE)
        .append(")");
}
