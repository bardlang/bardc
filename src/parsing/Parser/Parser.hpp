/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Parser class
*/

#pragma once

#include <Bardlang/lexing.hpp>
#include <istream>


namespace Bardlang::Parsing {
    class Parser {
        Lexing::Lexer m_Lexer;
        Lexing::Token m_Current;

        public:
            Parser(std::istream& input);

            void parse();

        private:
            // Grammar:

            // Parser state manip:
            void advance();
    };
}
