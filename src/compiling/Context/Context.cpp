/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Context class
*/

#include "Context.hpp"
#include <Bardlang/compiling.hpp>


Bardlang::Compiling::Context::Context(std::ostream& output)
    : m_Constants()
    , m_OutputStream(output)
{

}

void Bardlang::Compiling::Context::writeHeader(std::ostream &output) const
{
    Bytecode::Header header = generateHeader();

    output.write(
        reinterpret_cast<const char *>(&header),
        sizeof(Bytecode::Header)
    );

    for (const auto& cnst : m_Constants) {
        cnst->write(output);
    }
}
