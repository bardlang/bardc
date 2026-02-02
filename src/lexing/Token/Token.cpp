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
