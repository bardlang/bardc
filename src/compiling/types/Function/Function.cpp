/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Function Type class
*/

#include "Function.hpp"


Bardlang::Compiling::Types::Function::Function() noexcept
    : m_CompileTimeFunction{ 0, DYNAMIC_CHUNK_ID, { 0 } }
{

}

void Bardlang::Compiling::Types::Function::setCompileFunction(const IR::FunctionReference& fnc) noexcept
{
    m_CompileTimeFunction = fnc;
}

auto Bardlang::Compiling::Types::Function::clone() const -> std::unique_ptr<IBardlangType>
{
    auto clone = std::make_unique<Function>();
    clone->m_CompileTimeFunction = m_CompileTimeFunction;

    return clone;
}
