/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Token struct
*/

#pragma once

#include "../../utils/SourceInfo/SourceInfo.hpp"
#include <iostream>
#include <string>


namespace Bardlang::Lexing {
    enum class TokenType {
        // Single character:
        SEMICOLON,  // i.e. ';'
        LPAREN,     // i.e. '('
        RPAREN,     // i.e. ')'
        LBRACE,     // i.e. '{'
        RBRACE,     // i.e. '}'
        COMMA,      // i.e. ','
        ASSIGN,     // i.e. '='
        OP_ADD,     // i.e. '+'
        OP_SUB,     // i.e. '-'
        OP_MUL,     // i.e. '*'
        OP_DIV,     // i.e. '/'
        OP_MOD,     // i.e. '%'
        OP_NOT,     // i.e. '!'
        OP_LT,      // i.e. '<'
        OP_GT,      // i.e. '>'

        // Two-character:
        OP_EQUALS,   // i.e. "=="
        OP_NEQUALS,  // i.e. "!="
        OP_LT_EQ,    // i.e. "<="
        OP_GT_EQ,    // i.e. ">="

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
        SYMBOL,           // e.g. `variableName`
        INTEGER_LITERAL,  // e.g. `3`
        FLOAT_LITERAL,    // e.g. `3.2`
        STRING_LITERAL,   // e.g. `"Hello, World!"`

        // Misc:
        END,  // end of input
    };

    struct Token {
        TokenType type;
        std::string lexeme;
        Utils::SourceInfo source;
    };
}

namespace std {
    std::string to_string(Bardlang::Lexing::TokenType type);
}

std::ostream& operator<<(std::ostream& stream, Bardlang::Lexing::TokenType type);
std::ostream& operator<<(std::ostream& stream, const Bardlang::Lexing::Token& token);
