/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** ASTPrinter utility
*/

#include "ASTPrinter.hpp"
#include <Bardlang/parsing.hpp>
#include <iomanip>


Bardlang::Parsing::Passes::ASTPrinter::ASTPrinter(std::ostream& stream)
    : m_Depth(0)
    , m_Stream(stream)
{

}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::BinaryOperation& node)
{
    stream() << "binop:\n";

    m_Depth++;
    std::visit(*this, *node.lhs);
    stream() << node.op.lexeme << '\n';
    std::visit(*this, *node.rhs);
    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::Container& node)
{
    for (auto& element : node.nodes) {
        std::visit(*this, *element);
    }
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::DynamicFunctionCall& node)
{
    stream() << "function call:\n";

    m_Depth++;
    std::visit(*this, *node.function);
    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::Float32Literal& node)
{
    stream() << "float32: " << node.repr.lexeme << '\n';
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::FloatCast& node)
{

}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::FunctionDefinition& node)
{
    stream() << "function: ";
    std::visit(*this, *node.returnType);
    stream() << " " << node.name.lexeme << "()\n";

    stream() << "body:\n";
    m_Depth++;
    std::visit(*this, *node.definition);
    m_Depth--;

    m_Stream << '\n';
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::Int32Literal& node)
{
    stream() << "int32: " << node.repr.lexeme << '\n';
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::IntCast& node)
{

}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::PointerType& node)
{
    std::visit(*this, *node.baseType);
    m_Stream << '*';
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::Return& node)
{
    stream() << "return" << (node.value ? ":" : "") << "\n";

    if (!node.value)
        return;

    m_Depth++;
    std::visit(*this, *node.value);
    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::StaticFunctionCall& node)
{
    stream() << "function call: " << node.function.lexeme << "()\n";
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::StringLiteral& node)
{
    stream() << "string: " << node.repr.lexeme << '\n';
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::Type& node)
{
    m_Stream << node.name.lexeme;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::UintCast& node)
{

}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::UnaryOperation& node)
{

}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::VariableAccess& node)
{
    stream() << "variable: " << node.identifier.lexeme << '\n';
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::VariableAssignment& node)
{
    stream() << "assign to " << node.identifier.lexeme << ":\n";

    m_Depth++;
    std::visit(*this, *node.value);
    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Nodes::VariableDeclaration& node)
{
    stream() << "declare variable " << node.identifier.lexeme << ":\n";

    m_Depth++;
    stream() << "type: ";
    std::visit(*this, *node.type);
    stream() << '\n';

    if (node.initValue) {
        stream() << "value:\n";
        m_Depth++;
        std::visit(*this, *node.initValue);
        m_Depth--;
    }

    m_Depth--;
}
