/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguousFloatingDotException
*/

#pragma once

#include "../LexerException/LexerException.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class AmbiguousFloatingDotException : public LexerException {
        static constexpr std::string_view ERROR_CODE = "BLEX110103";

        public:
            AmbiguousFloatingDotException(const Lexing::Token& offender);
    };
}
