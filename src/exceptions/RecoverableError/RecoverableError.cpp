/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** RecoverableError class
*/

#include "RecoverableError.hpp"


Bardlang::Exceptions::RecoverableError::RecoverableError() noexcept
    : m_Message()
{

}

Bardlang::Exceptions::RecoverableError::RecoverableError(std::string_view msg)
    : m_Message(msg)
{

}
