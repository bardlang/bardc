/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IncompatibleTypesException
*/

#include "IncompatibleTypesException.hpp"
#include <Bardlang/compiling/types.hpp>
#include <sstream>


Bardlang::Exceptions::IncompatibleTypesException::IncompatibleTypesException(const Compiling::IType& a, const Compiling::IType& b)
    : CompileError(generateMessage(a, b))
{

}

std::string Bardlang::Exceptions::IncompatibleTypesException::generateMessage(const Compiling::IType& a, const Compiling::IType& b)
{
    std::ostringstream msg;

    msg << "incompatible type between values of type "
        << "'" << a.name() << "'" << " and "
        << "'" << b.name() << "'";

    return msg.str();
}
