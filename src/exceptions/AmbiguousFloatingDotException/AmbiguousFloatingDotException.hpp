/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguousFloatingDotException
*/

#pragma once

#include "../LexerException/LexerException.hpp"


namespace Bardlang::Exceptions {
    class AmbiguousFloatingDotException : public LexerException {
        public:
            AmbiguousFloatingDotException(std::size_t line, std::size_t col);
    };
}
