/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** SyntaxError
*/

#include "SyntaxError.hpp"
#include <Bardlang/lexing.hpp>
#include <sstream>


Bardlang::Exceptions::SyntaxError::SyntaxError(std::string_view msg)
    : BaseException(msg)
{

}

Bardlang::Exceptions::SyntaxError Bardlang::Exceptions::SyntaxError::fromToken(const Bardlang::Lexing::Token& token)
{
    std::stringstream msg;

    msg << "error: "
        << "unexpected token "
        << '"' << token.lexeme << '"'
        << ' '
        << "("
        << "ln. " << token.line << ", "
        << "col. " << token.col
        << ")";

    return SyntaxError(msg.str());
}

Bardlang::Exceptions::SyntaxError Bardlang::Exceptions::SyntaxError::fromToken(const Bardlang::Lexing::Token& token, Bardlang::Lexing::TokenType expected)
{
    std::stringstream msg;

    msg << "error: "
        << "invalid token "
        << '"' << token.lexeme << '"'
        << " <" << token.type << ">; "
        << "expected " << expected << " "
        << "("
        << "ln. " << token.line << ", "
        << "col. " << token.col
        << ")";

    return SyntaxError(msg.str());
}
