/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** LexerTokenStream class
*/

#pragma once

#include "../ITokenStream.hpp"
#include "../../Lexer/Lexer.hpp"


namespace Bardlang::Lexing {
    class LexerTokenStream : public ITokenStream {
        Lexer m_Lexer;

        public:
            LexerTokenStream(const Lexer& lexer);
            LexerTokenStream(Lexer&& lexer);

            inline Token read() { return m_Lexer.getToken(); }
    };
}
