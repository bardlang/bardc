/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** LValue Type class
*/

#include "LValue.hpp"

Bardlang::Compiling::Types::LValue::LValue(std::unique_ptr<IType>&& type, std::size_t variableId)
    : m_BaseType(std::move(type))
    , m_VariableID(variableId)
{

}

auto Bardlang::Compiling::Types::LValue::clone() const -> std::unique_ptr<IType>
{
    return std::make_unique<LValue>(m_BaseType->clone(), m_VariableID);
}
