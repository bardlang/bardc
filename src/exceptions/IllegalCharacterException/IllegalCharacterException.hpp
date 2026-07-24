/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IllegalCharacterException
*/

#pragma once

#include "../LexerException/LexerException.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class IllegalCharacterException : public LexerException {
        static constexpr std::string_view ERROR_CODE = "BLEX110101";

        public:
            IllegalCharacterException(const Lexing::Token& offender);
    };
}
