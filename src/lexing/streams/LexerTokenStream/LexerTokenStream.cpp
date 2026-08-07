/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** LexerTokenStream class
*/

#include "LexerTokenStream.hpp"


Bardlang::Lexing::LexerTokenStream::LexerTokenStream(const Lexer& lexer)
    : m_Lexer(lexer)
{

}

Bardlang::Lexing::LexerTokenStream::LexerTokenStream(Lexer&& lexer)
    : m_Lexer(std::move(lexer))
{

}
