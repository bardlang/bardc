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


Bardlang::Compiling::Compiler::Compiler()
    : m_OutputPath("out.bl.ir")
    , m_Errors()
    , m_EnableErrors(true)
{

}

void Bardlang::Compiling::Compiler::compile(const std::filesystem::path& path)
{
    std::ifstream fileStream(path);
    Utils::SourceFile file(fileStream, path.c_str());

    return compile(file);
}

void Bardlang::Compiling::Compiler::compile(std::istream& stream, std::string_view path)
{
    Utils::SourceFile file(stream, path);
    return compile(file);
}

void Bardlang::Compiling::Compiler::compile(Utils::SourceFile& input)
{
    m_Errors.setSource(input);

    Lexing::LexerTokenStream tokens(input.handle());
    Parsing::Parser parser(tokens, m_Errors);

    auto ast = parser.parse();

    Context context(m_Errors);
    std::visit(Visitor(context), *ast);

    if (m_Errors) {
        printErrors();
        return;
    }

    std::ofstream output(m_OutputPath);
    if (!output)
        throw std::runtime_error("failed to open file " + m_OutputPath.string());

    context.write(output);

    printErrors();  // display warnings if there are any
}

void Bardlang::Compiling::Compiler::printErrors()
{
    if (!m_EnableErrors)
        return;

    m_Errors.print(std::cerr);
}
