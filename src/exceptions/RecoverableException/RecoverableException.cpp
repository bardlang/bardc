/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** RecoverableException class
*/

#include "RecoverableException.hpp"


Bardlang::Exceptions::RecoverableException::RecoverableException() noexcept
    : Exception()
    , m_Emitter(DEFAULT_EMITTER)
{

}

Bardlang::Exceptions::RecoverableException::RecoverableException(std::string_view msg, std::string_view emitter)
    : Exception(msg)
    , m_Emitter(emitter)
{

}
