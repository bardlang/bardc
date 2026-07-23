/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** UnsupportedConversionException class
*/

#include "UnsupportedConversionException.hpp"
#include <Bardlang/lexing.hpp>


Bardlang::Exceptions::UnsupportedConversionException::UnsupportedConversionException(Utils::SourceInfo source, std::string_view from, std::string_view to)
    : CompilerException(source)
{
    m_Message
        .append("unable to convert value of type '")
        .append(from)
        .append("' to value of type '")
        .append(to)
        .append("' (")
        .append(ERROR_CODE)
        .append(")");
}
