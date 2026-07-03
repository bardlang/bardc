/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler class
*/

#include "Compiler.hpp"
#include <Bardlang/compiling.hpp>
#include <Bardlang/parsing.hpp>
#include <fstream>
#include <ios>
#include <sstream>


Bardlang::Compiling::Compiler::Compiler()
    : m_OutputPath("out.bl.ir")
{

}

void Bardlang::Compiling::Compiler::compile(std::string_view input)
{
    std::istringstream inputStream(input.data());

    return compile(inputStream);
}

void Bardlang::Compiling::Compiler::compile(std::istream& input)
{
    std::ofstream output(m_OutputPath);
    if (!output) {
        throw std::runtime_error("failed to open file");  // TODO: update error type + msg
    }

    compile(input, output);
}

void Bardlang::Compiling::Compiler::compile(std::istream& input, std::ostream& output)
{
    Parsing::Parser parser(input);
    auto ast = parser.parse();

    Context context(output);

    context.writeHeader();  // write default values
    std::visit(Visitor(context), *ast);
    context.writeHeader();  // overwrite defaults
}
