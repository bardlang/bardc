/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** CompilerException class
*/

#include "CompilerException.hpp"


Bardlang::Exceptions::CompilerException::CompilerException() noexcept
    : RecoverableException()
{

}

Bardlang::Exceptions::CompilerException::CompilerException(std::string_view message)
    : RecoverableException()
{
    m_Message.append(message);
}

Bardlang::Exceptions::CompilerException::CompilerException(Utils::SourceInfo source)
    : RecoverableException(source)
{

}
