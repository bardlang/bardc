/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** LexerException class
*/

#pragma once

#include "../RecoverableException/RecoverableException.hpp"


namespace Bardlang::Exceptions {
    class LexerException : public RecoverableException {
        static constexpr std::string_view EMITTER = "lexer";

        public:
            LexerException() noexcept;
            LexerException(Utils::SourceInfo source);
    };
}
