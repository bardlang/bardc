/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** SyntaxError
*/

#pragma once


#include "../BaseException/BaseException.hpp"


namespace Bardlang::Lexing {
    struct Token;
    enum class TokenType;
}

namespace Bardlang::Exceptions {

    class SyntaxError : public BaseException {
        public:
            SyntaxError(std::string_view msg);

            static SyntaxError fromToken(const Lexing::Token& token);
            static SyntaxError fromToken(const Lexing::Token& token, Lexing::TokenType expected);
    };
}
