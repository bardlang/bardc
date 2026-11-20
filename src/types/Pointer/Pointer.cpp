/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Pointer type
*/

#include "Pointer.hpp"


Bardlang::Types::Pointer::Pointer(std::unique_ptr<IType>&& base)
    : m_BaseType(std::move(base))
    , m_Name(std::string(m_BaseType->name()).append("*"))
{

}
