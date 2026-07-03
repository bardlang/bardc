/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler Context class
*/

#include "Context.hpp"
#include <Bardlang/exceptions.hpp>
#include <IR/bytecode.hpp>


Bardlang::Compiling::Context::Context(std::ostream& output)
    : m_Output(output)
    , m_Header{
        .magic = IR::MAGIC_NUMBER,
        .version = IR::LANGUAGE_VERSION,
        .chunk_count = 1,
        .stack_size = DEFAULT_STACK_SIZE,
    }
    , m_Chunks()
{
    // Ensure there is always at least
    // one chunk / function (main)
    newFunction("main");
}

void Bardlang::Compiling::Context::newFunction(std::string_view name)
{
    auto [it, _] = m_Functions.emplace(std::string(name), IR::FunctionReference{
        .arity = 0,
        .chunk = m_Chunks.size(),
        .name = { 0 },
    });

    auto end = name.copy(it->second.name, IR::FUNCTION_NAME_MAX_LENGTH - 1);
    it->second.name[end] = '\0';

    // Create a new chunk for the function
    m_Chunks.emplace_back();
}
