/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** LexerException class
*/

#include "LexerException.hpp"


Bardlang::Exceptions::LexerException::LexerException() noexcept
    : RecoverableException()
{
    m_Emitter = EMITTER;
}

Bardlang::Exceptions::LexerException::LexerException(std::string_view msg)
    : RecoverableException(msg, EMITTER)
{

}
