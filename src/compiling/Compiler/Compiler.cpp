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
#include <sstream>


Bardlang::Compiling::Compiler::Compiler()
    : m_OutputPath("a.out")
{

}

void Bardlang::Compiling::Compiler::compile(std::string_view input)
{
    std::istringstream inputStream(input.data());

    return compile(inputStream);
}

void Bardlang::Compiling::Compiler::compile(std::istream& input)
{
    std::ofstream output;

    Parsing::Parser parser(input);
    auto ast = parser.parse();

    output.open(m_OutputPath);

    Context context(output);
    std::visit(Visitor(context), *ast);

    context.writeHeader(output);

    output.close();
}
