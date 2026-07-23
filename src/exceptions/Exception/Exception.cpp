/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Exception class
*/

#include "Exception.hpp"


Bardlang::Exceptions::Exception::Exception() noexcept
    : m_Message()
    , m_SourceInfo()
{

}

Bardlang::Exceptions::Exception::Exception(std::string_view msg)
    : m_Message(msg)
    , m_SourceInfo()
{

}
