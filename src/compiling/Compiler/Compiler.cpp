/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler class
*/

#include "Compiler.hpp"
#include <Bardlang/parsing.hpp>
#include <Bardlang/utils.hpp>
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
    Parsing::Parser parser(input);

    auto ast = parser.parse();
    // FIXME: temporary

    std::visit(Utils::ASTPrinter(std::cout), *ast);
}
