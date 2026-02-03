/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnmatchedQuotesException class
*/

#include "UnmatchedQuotesException.hpp"


static std::string generateMessage(char c, std::size_t line, std::size_t col)
{
    std::string msg = "unmatched quote `";
    msg.append(std::string(1, c) + "` (ln. " + std::to_string(line) + ", col. " + std::to_string(col) + ")");

    return msg;
}

Bardlang::Exceptions::UnmatchedQuotesException::UnmatchedQuotesException(char expected, std::size_t line, std::size_t col)
    : LexerException(generateMessage(expected, line, col))
{

}
