/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Token struct
*/

#pragma once

#include <iostream>
#include <string>


namespace Bardlang::Lexing {
    enum class TokenType {
        // Single character:
        LPAREN,
        RPAREN,
        LBRACE,
        RBRACE,
        ASSIGN,
        SEMICOLON,

        // Two-character:
        OP_EQUALS,

        // Keywords:
        RETURN,
        IF,
        ELSE,
        WHILE,
        FOR,
        CONTINUE,
        BREAK,
        SCENE,

        // Dynamic tokens:
        SYMBOL,
        INTEGER_LITERAL,
        FLOAT_LITERAL,
        STRING_LITERAL,

        // Misc:
        END,
    };

    struct Token {
        TokenType type;
        std::string lexeme;
        std::size_t line;
        std::size_t col;
    };
}

namespace std {
    std::string to_string(Bardlang::Lexing::TokenType type);
}

std::ostream& operator<<(std::ostream& stream, Bardlang::Lexing::TokenType type);
std::ostream& operator<<(std::ostream& stream, const Bardlang::Lexing::Token& token);
