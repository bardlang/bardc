/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** InstructionChunk struct
*/

#include "InstructionChunk.hpp"
#include <Bardlang/exceptions.hpp>


auto Bardlang::Compiling::InstructionChunk::header() -> IR::InstructionChunkHeader
{
    // TODO: implement
    return {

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
