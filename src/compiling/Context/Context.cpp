/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Context class
*/

#include "Context.hpp"
#include <Bardlang/compiling.hpp>
#include <IR/bytecode.hpp>
#include <IR/utils.hpp>


Bardlang::Compiling::Context::Context()
    : m_Constants()
    , m_OutputStream()
{

}

/**
 * Creates a new stack on top of
 * the current stack (if any).
 */
void Bardlang::Compiling::Context::pushStack()
{
    Stack *parent = !m_Stack.empty()
        ? &m_Stack.back()
        : nullptr;

    std::uint32_t offset = parent
        ? parent->getOffset()
        : 0;

    m_Stack.emplace_back(offset, parent);
}

/**
 * Writes the resulting program into
 * the specified result buffer.
 */
void Bardlang::Compiling::Context::writeResult(std::ostream &output)
{
    writeHeader(output);
    writeInstructions(output);
}

/**
 * Writes the header section into the
 * specified output buffer.
 */
void Bardlang::Compiling::Context::writeHeader(std::ostream &output) const
{
    IR::Header header = generateHeader();

    IR::Utils::write(output, header);

    for (const auto& cnst : m_Constants) {
        cnst->write(output);
    }
}

/**
 * Writes the instructions stored in
 * the context's intermediate buffer
 * into the specified output buffer.
 */
void Bardlang::Compiling::Context::writeInstructions(std::ostream& output)
{
    m_OutputStream.seekg(0);

    constexpr std::size_t buffSize = 4096;
    char buff[buffSize] = { 0 };

    std::size_t readSize = buffSize;
    while (readSize == buffSize) {
        readSize = m_OutputStream.readsome(buff, buffSize);
        output.write(buff, readSize);
    }
}
