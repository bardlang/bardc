/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Parser class
*/

#include "Parser.hpp"


Bardlang::Parsing::Parser::Parser(std::istream& input)
    : m_Lexer(input)
{
    advance();
}

/**
 * Advances the parser to the next
 * token.
 */
void Bardlang::Parsing::Parser::advance()
{
    m_Current = m_Lexer.getToken();
}
