/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** SpanTokenStream class
*/

#include "SpanTokenStream.hpp"


Bardlang::Lexing::SpanTokenStream::SpanTokenStream(std::span<const Token> tokens)
    : m_Tokens(tokens)
{

}

auto Bardlang::Lexing::SpanTokenStream::read() -> Token
{
    if (m_Tokens.empty())
        return { .type = TokenType::END, .lexeme = {}, .source = { .index = 0, .length = 1 }, };

    const Token& token = m_Tokens.front();
    m_Tokens = m_Tokens.subspan(1);
    return token;  // token ref is still valid since a span doesn't own anything
}
