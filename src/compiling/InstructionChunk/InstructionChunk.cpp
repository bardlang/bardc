/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** InstructionChunk struct
*/

#include "InstructionChunk.hpp"
#include <Bardlang/exceptions.hpp>


/**
 * Creates an instruction chunk
 * header based on the current
 * state of the instruction chunk.
 */
auto Bardlang::Compiling::InstructionChunk::header() const noexcept -> IR::InstructionChunkHeader
{
    return {
        .constant_pool_size   = constants.size(),
        .instructions_size    = instructions.size(),
        .local_variables_size = totalVariableSize(),
    };
}

/**
 * Retrieves the ID of the given
 * variable by name.
 *
 * If the variable name hasn't
 * been declared, this results
 * in an UndeclaredVariableException.
 */
std::size_t Bardlang::Compiling::InstructionChunk::variableId(const std::string& name) const
{
    auto it = variables.find(name);

    if (it == variables.end())
        throw Exceptions::UndeclaredVariableException(name);

    return std::distance(variables.begin(), it);
}

/**
 * Writes the instruction chunk
 * into the given output stream.
 */
void Bardlang::Compiling::InstructionChunk::write(std::ostream& output) const
{
    auto chunkHeader = header();

    output.write(reinterpret_cast<const char*>(&chunkHeader), sizeof(chunkHeader));
    output.write(reinterpret_cast<const char*>(constants.data()), constants.size());
    output.write(reinterpret_cast<const char*>(instructions.data()), instructions.size());
}

/**
 * Computes the total size, in bytes,
 * that all variables stored in the
 * chunk take up.
 */
std::size_t Bardlang::Compiling::InstructionChunk::totalVariableSize() const noexcept
{
    std::size_t size = 0;

    for (auto& [_, value] : variables) {
        size += value->size();
    }

    return size;
}
