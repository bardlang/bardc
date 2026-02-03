/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnmatchedQuotesException
*/

#pragma once

#include "../LexerException/LexerException.hpp"


namespace Bardlang::Exceptions {
    class UnmatchedQuotesException : public LexerException {
        public:
            UnmatchedQuotesException(char expected, std::size_t line, std::size_t col);
    };
}
