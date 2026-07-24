/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** SyntaxError class
*/

#pragma once

#include "../RecoverableException/RecoverableException.hpp"
#include "../../lexing/Token/Token.hpp"


namespace Bardlang::Exceptions {
    class SyntaxError : public RecoverableException {
        static constexpr std::string_view ERROR_CODE = "BLEX21101";

        public:
            SyntaxError(const Lexing::Token& unexpected);
            SyntaxError(const Lexing::Token& encountered, Lexing::TokenType expected);
    };
}
