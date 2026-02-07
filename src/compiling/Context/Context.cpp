/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Context class
*/

#include "Context.hpp"
#include <Bardlang/compiling.hpp>


Bardlang::Compiling::Context::Context()
    : m_Constants()
    , m_OutputStream()
{

}

void Bardlang::Compiling::Context::write(std::ostream &output)
{
    writeHeader(output);
    writeProgram(output);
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

void Bardlang::Compiling::Context::writeProgram(std::ostream& output)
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
