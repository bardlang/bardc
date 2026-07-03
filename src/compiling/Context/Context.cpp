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
    , m_HeaderPos(m_Output.tellp())
    , m_Header{
        .magic = IR::MAGIC_NUMBER,
        .version = IR::LANGUAGE_VERSION,
        .chunk_count = 0,
        .stack_size = 2'097'152,
    }
    , m_InstructionHeader()
    , m_CurrentInstructions()
    , m_FunctionIds()
{
    if (m_HeaderPos < 0)
        throw Exceptions::CompileError("given output stream doesn't support seeking");

    m_InstructionHeader.chunk_id = IR::RESERVED_FUNCTION_INDICES;
}

/**
 * Associates the specified function name
 * with the current chunk (using its id).
 */
void Bardlang::Compiling::Context::setChunkName(const std::string& name)
{
    m_FunctionIds[name] = m_InstructionHeader.chunk_id;
}

/**
 * Writes the file header at m_HeaderPos
 * in the output file.
 */
void Bardlang::Compiling::Context::writeHeader()
{
    auto currentPos = getOutputPos();

    if (currentPos != m_HeaderPos)
        setOutputPos(m_HeaderPos);

    m_Output.write(reinterpret_cast<const char*>(&m_Header), sizeof(IR::Header));

    if (currentPos != m_HeaderPos)
        setOutputPos(currentPos);
}

/**
 * Writes the current chunk into the
 * output and starts a new chunk.
 */
void Bardlang::Compiling::Context::writeChunk()
{
    m_Output.write(
        reinterpret_cast<char*>(&m_InstructionHeader),
        sizeof(IR::InstructionChunkHeader)
    );

    m_Output.write(
        reinterpret_cast<char*>(m_CurrentInstructions.data()),
        m_CurrentInstructions.size() * sizeof(uint8_t)
    );

    m_Header.chunk_count++;

    auto newId = ++m_InstructionHeader.chunk_id;
    m_InstructionHeader = { 0 };
    m_InstructionHeader.chunk_id = newId;

    m_CurrentInstructions.clear();
}
