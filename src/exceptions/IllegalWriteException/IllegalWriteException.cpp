/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IllegalWriteException class
*/

#include "IllegalWriteException.hpp"


Bardlang::Exceptions::IllegalWriteException::IllegalWriteException(Utils::SourceInfo source)
    : CompilerException(source)
{
    m_Message
        .append("attempt to write to read-only memory (")
        .append(ERROR_CODE)
        .append(")");
}
