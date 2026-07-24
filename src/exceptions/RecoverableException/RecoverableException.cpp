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

Bardlang::Exceptions::RecoverableException::RecoverableException(Utils::SourceInfo source, std::string_view emitter)
    : Exception()
    , m_Emitter(emitter)
{
    m_SourceInfo = source;
}
