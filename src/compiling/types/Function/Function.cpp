/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Function Type class
*/

#include "Function.hpp"


Bardlang::Compiling::Types::Function::Function() noexcept
    : m_CompileChunkId(DYNAMIC_CHUNK_ID)
{

}

void Bardlang::Compiling::Types::Function::setCompileFunction(const IR::FunctionReference& fnc) noexcept
{
    m_CompileChunkId = fnc.chunk;
}
