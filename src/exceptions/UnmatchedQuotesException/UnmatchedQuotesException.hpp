/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnmatchedQuotesException
*/

#pragma once

#include "../LexerException/LexerException.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class UnmatchedQuotesException : public LexerException {
        static constexpr std::string_view ERROR_CODE = "BLEX110102";

        public:
            UnmatchedQuotesException(const Lexing::Token& offender);
    };
}
