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
    , m_Errors()
    , m_EnableErrors(true)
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

    Context context(m_Errors);

    std::visit(Visitor(context), *ast);

    if (m_Errors) {
        printErrors();
        return;
    }

    std::ofstream output(m_OutputPath);
    if (!output)
        throw std::runtime_error("failed to open file");  // TODO: update error type + msg

    context.write(output);

    printErrors();  // display warnings if there are any
}

void Bardlang::Compiling::Compiler::printErrors()
{
    if (!m_EnableErrors)
        return;

    m_Errors.print(std::cerr);
}
