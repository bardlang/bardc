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
    m_Emitter = "compiler";
}

Bardlang::Exceptions::CompilerException::CompilerException(std::string_view message, std::optional<Utils::SourceInfo> source)
    : RecoverableException()
{
    m_Emitter = "compiler";
    m_SourceInfo = source;
    m_Message.append(message);
}

Bardlang::Exceptions::CompilerException::CompilerException(Utils::SourceInfo source)
    : RecoverableException(source, "compiler")
{

}
