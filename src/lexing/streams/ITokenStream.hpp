/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ITokenStream interface
*/

#pragma once

#include "../Token/Token.hpp"


namespace Bardlang::Lexing {
    class ITokenStream {
        public:
            virtual ~ITokenStream() = default;

            virtual Token read() = 0;
    };
}
