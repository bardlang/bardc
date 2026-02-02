/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IllegalCharacterException
*/

#include "IllegalCharacterException.hpp"
#include <sstream>


static std::string generateMessage(char c, std::size_t line, std::size_t col)
{
    std::stringstream msg;

    msg << "illegal character "
        << "'" << c << "' "
        << "("
        << "ln. " << line << ", "
        << "col. " << col
        << ")";

    return msg.str();
}

Bardlang::Exceptions::IllegalCharacterException::IllegalCharacterException(char offendingChar, std::size_t line, std::size_t col)
    : LexerException(generateMessage(offendingChar, line, col))
{

}
