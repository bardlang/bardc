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

Bardlang::Exceptions::UnsupportedOperationException::UnsupportedOperationException(Utils::SourceInfo source, std::string_view operation, std::string_view type)
    : CompilerException(source)
{
    m_Message
        .append("unsupported operation '")
        .append(operation)
        .append("' for type '")
        .append(type)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}

Bardlang::Exceptions::UnsupportedOperationException::UnsupportedOperationException(Utils::SourceInfo source, std::string_view operation, std::string_view typeA, std::string_view typeB)
    : CompilerException(source)
{
    m_Message
        .append("unsupported operation '")
        .append(operation)
        .append("' between types '")
        .append(typeA)
        .append("' and '")
        .append(typeB)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
