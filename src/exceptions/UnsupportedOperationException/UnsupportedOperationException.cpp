/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnsupportedOperationException class
*/

#include "UnsupportedOperationException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::UnsupportedOperationException::UnsupportedOperationException(Utils::SourceInfo source, std::string_view operation)
    : CompilerException(source)
{
    m_Message
        .append("unsupported operation '")
        .append(operation)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
