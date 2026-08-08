/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** InstructionChunk struct
*/

#include "InstructionChunk.hpp"
#include <Bardlang/compiling/types.hpp>
#include <Bardlang/exceptions.hpp>


Bardlang::Compiling::InstructionChunk::InstructionChunk() noexcept
    : m_Variables()
    , m_NextId(1)
    , constants()
    , instructions()
{

}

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
 * Retrieves a variable reference.
 *
 * If there is no variable that
 * corresponds to the given name,
 * a nullopt is returned instead.
 */
auto Bardlang::Compiling::InstructionChunk::getVariable(const std::string& name) const noexcept -> std::optional<VariableRef>
{
    auto it = m_Variables.find(name);
    if (it == m_Variables.end())
        return std::nullopt;

    return VariableRef{ *it->second.value, it->second.id };
}

/**
 * Sets the variable of the specified
 * name to the given value.
 *
 * If successful, a VariableRef is returned.
 * Otherwise, a nullopt is returned.
 */
auto Bardlang::Compiling::InstructionChunk::setVariable(const std::string& name, std::unique_ptr<IType>&& value) -> std::optional<VariableRef>
{
    auto [it, success] = m_Variables.emplace(name, LocalVariable{ 0 });
    if (!success)
        return std::nullopt;

    auto& variable = it->second;
    variable.id = m_NextId++;
    variable.value = std::make_unique<Types::LValue>(std::move(value), variable.id);

    return VariableRef{ *variable.value, variable.id };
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

    for (auto& [_, variable] : m_Variables) {
        size += variable.value->size();
    }

    return size;
}
