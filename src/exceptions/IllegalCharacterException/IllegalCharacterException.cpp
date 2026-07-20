/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IllegalCharacterException
*/

#include "IllegalCharacterException.hpp"
#include <Bardlang/lexing.hpp>
#include <sstream>


Bardlang::Exceptions::IllegalCharacterException::IllegalCharacterException(const Lexing::Token& token)
    : LexerException()
{
    std::ostringstream msg;

    token.source.prettyPrint(, std::ostream &output, std::string_view colorSequence)
    msg << token.source << std::endl;

    m_Message.append("\033[1;31m");
}
