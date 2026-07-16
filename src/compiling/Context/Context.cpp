/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler Context class
*/

#include "Context.hpp"
#include <Bardlang/compiling/types.hpp>
#include <Bardlang/exceptions.hpp>
#include <IR/bytecode.hpp>


Bardlang::Compiling::Context::Context()
    : m_Header{
        .magic = IR::MAGIC_NUMBER,
        .version = IR::LANGUAGE_VERSION,
        .chunk_count = 0,
        .stack_size = DEFAULT_STACK_SIZE,
    }
    , m_Functions()
    , m_Chunks()
    , m_CurrentChunk(nullptr)
    , types()
{
    loadDefaultTypes();

    // Ensure there is always at least
    // one chunk / function (main)
    newFunctionUnsafe("main");
}

void Bardlang::Compiling::Context::newFunction(std::string_view name)
{
    if (name == "main") {
        m_CurrentChunk = &m_Chunks[0];
        return;
    }

    return newFunctionUnsafe(name);
}

/**
 * Writes the bytecode the context
 * generated into the given output
 * stream.
 */
void Bardlang::Compiling::Context::write(std::ostream& output) const
{
    output.write(reinterpret_cast<const char*>(&m_Header), sizeof(IR::Header));

    for (auto& chunk : m_Chunks) {
        chunk.write(output);
    }
}

void Bardlang::Compiling::Context::newFunctionUnsafe(std::string_view name)
{
    auto [it, _] = m_Functions.emplace(std::string(name), IR::FunctionReference{
        .arity = 0,
        .chunk = m_Chunks.size(),
        .name = { 0 },
    });

    auto end = name.copy(it->second.name, IR::FUNCTION_NAME_MAX_LENGTH - 1);
    it->second.name[end] = '\0';

    // Create a new chunk for the function
    auto& newChunk = m_Chunks.emplace_back();
    m_CurrentChunk = &newChunk;

    m_Header.chunk_count = m_Chunks.size();
}

void Bardlang::Compiling::Context::loadDefaultTypes()
{
    types.registerType<Types::Bool>();
    types.registerType<Types::Char>();
    types.registerType<Types::Float32>();
    types.registerType<Types::Float64>();
    types.registerType<Types::Int32>();
    types.registerType<Types::Int64>();
    types.registerType<Types::Uint32>();
    types.registerType<Types::Uint64>();
    // types["string"]  = BLString{};
}
