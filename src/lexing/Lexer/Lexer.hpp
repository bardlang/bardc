/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Lexer class
*/

#pragma once

#include "../Token/Token.hpp"
#include <istream>


namespace Bardlang::Lexing {
    class Lexer {
        std::istream& m_Input;
        std::string m_CharBuf;
        std::size_t m_Index;
        std::size_t m_Line;
        std::size_t m_Col;
        char m_Next;

        public:
            Lexer(std::istream& input);

            Token getToken();

        private:
            // Token creation:
            Token createToken(TokenType type);
            Token createSymbol();
            Token createString();
            Token createNumber();

            // Lexer state manipulation:
            char consume();
            char skip();
            char peek();
            char peekNext();
            bool match(char c);

            // Ignored character:
            void skipWhitespace();
            bool skipComment();
            void skipIgnored();

            // Utils:
            static TokenType getKeywordType(const std::string& identifier);
            static TokenType matchKeyword(const std::string& id, std::string_view ref, TokenType type);
            static bool isWhitespace(char c);
            static bool isDigit(char c);
            static bool isSymbol(char c, bool isFirst = false);
    };
}
