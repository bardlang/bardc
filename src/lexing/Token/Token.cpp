/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Token struct
*/

#include "Token.hpp"


std::string std::to_string(Bardlang::Lexing::TokenType type)
{
    switch (type) {
        // Single character:
        case Bardlang::Lexing::TokenType::SEMICOLON: return "SEMICOLON";
        case Bardlang::Lexing::TokenType::LPAREN: return "LPAREN";
        case Bardlang::Lexing::TokenType::RPAREN: return "RPAREN";
        case Bardlang::Lexing::TokenType::LBRACE: return "LBRACE";
        case Bardlang::Lexing::TokenType::RBRACE: return "RBRACE";
        case Bardlang::Lexing::TokenType::COMMA: return "COMMA";
        case Bardlang::Lexing::TokenType::ASSIGN: return "ASSIGN";
        case Bardlang::Lexing::TokenType::OP_ADD: return "OP_ADD";
        case Bardlang::Lexing::TokenType::OP_SUB: return "OP_SUB";
        case Bardlang::Lexing::TokenType::OP_MUL: return "OP_MUL";
        case Bardlang::Lexing::TokenType::OP_DIV: return "OP_DIV";
        case Bardlang::Lexing::TokenType::OP_MOD: return "OP_MOD";
        case Bardlang::Lexing::TokenType::OP_LT: return "OP_LT";
        case Bardlang::Lexing::TokenType::OP_GT: return "OP_GT";

        // Two-character:
        case Bardlang::Lexing::TokenType::OP_EQUALS: return "OP_EQUALS";
        case Bardlang::Lexing::TokenType::OP_NEQUALS: return "OP_NEQUALS";
        case Bardlang::Lexing::TokenType::OP_LT_EQ: return "OP_LT_EQ";
        case Bardlang::Lexing::TokenType::OP_GT_EQ: return "OP_GT_EQ";

        // Keywords:
        case Bardlang::Lexing::TokenType::RETURN: return "RETURN";
        case Bardlang::Lexing::TokenType::IF: return "IF";
        case Bardlang::Lexing::TokenType::ELSE: return "ELSE";
        case Bardlang::Lexing::TokenType::WHILE: return "WHILE";
        case Bardlang::Lexing::TokenType::FOR: return "FOR";
        case Bardlang::Lexing::TokenType::CONTINUE: return "CONTINUE";
        case Bardlang::Lexing::TokenType::BREAK: return "BREAK";
        case Bardlang::Lexing::TokenType::SCENE: return "SCENE";

        // Dynamic tokens:
        case Bardlang::Lexing::TokenType::SYMBOL: return "SYMBOL";
        case Bardlang::Lexing::TokenType::INTEGER_LITERAL: return "INTEGER_LITERAL";
        case Bardlang::Lexing::TokenType::FLOAT_LITERAL: return "FLOAT_LITERAL";
        case Bardlang::Lexing::TokenType::STRING_LITERAL: return "STRING_LITERAL";

        // Misc:
        case Bardlang::Lexing::TokenType::END: return "END";
        default: return "<?>";
    }
}

std::ostream& operator<<(std::ostream& stream, Bardlang::Lexing::TokenType type)
{
    return stream << std::to_string(type);
}

std::ostream& operator<<(std::ostream& stream, const Bardlang::Lexing::Token& token)
{
    return stream << "{ "
                  << token.type << ", "
                  << '"' << token.lexeme << '"'
                  << " } "
                  << "("
                  << "ln. " << token.line << ", "
                  << "col. " << token.col
                  << ")";
}
