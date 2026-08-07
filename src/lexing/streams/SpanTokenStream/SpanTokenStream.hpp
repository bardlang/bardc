/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** SpanTokenStream class
*/

#pragma once

#include "../ITokenStream.hpp"
#include <span>


namespace Bardlang::Lexing {
    class SpanTokenStream : public ITokenStream {
        std::span<Token> m_Tokens;

        public:
            SpanTokenStream(std::span<Token> tokens);

            Token read();
    };
}
