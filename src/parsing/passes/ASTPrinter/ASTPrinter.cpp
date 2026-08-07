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

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::AmbiguousSymbolStatementNode& node)
{
    // We don't have info on types anyways,
    // so just print it as a declaration always.
    std::visit(*this, *node.resolveAsDeclaration());
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::BinaryOperationNode& node)
{
    stream() << "Binary Operation: " << node.op().lexeme << "\n";

    m_Depth++;

    stream() << "LHS:\n";
    m_Depth++;
    std::visit(*this, *node.left());
    m_Depth--;

    stream() << "RHS:\n";
    m_Depth++;
    std::visit(*this, *node.right());
    m_Depth--;

    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::ContainerNode& node)
{
    stream() << "Container:\n";

    m_Depth++;
    for (const auto& subNode : node) {
        std::visit(*this, *subNode);
        m_Stream << "\n";
    }
    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::FloatLiteralNode& node)
{
    stream() << "Float: "
             << std::fixed << std::setprecision(2) << node.value()
             << "\n";
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::FunctionCallNode& node)
{
    stream() << "Function Call:\n";

    m_Depth++;

    stream() << "fnc:\n";
    m_Depth++;
    std::visit(*this, node.getFnc());
    m_Depth--;

    stream() << "args:\n";
    m_Depth++;
    for (const auto& arg : node.getArgs()) {
        std::visit(*this, *arg);
    }
    m_Depth--;

    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::FunctionDefinitionNode& node)
{
    stream() << "Function: " << node.getType().lexeme << " " << node.getName().lexeme << "()" << "\n";

    m_Depth++;

    stream() << "body:\n";
    m_Depth++;
    std::visit(*this, *node.getDefinition());
    m_Depth--;

    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::IntegerLiteralNode& node)
{
    stream() << "Integer: "
             << node.value()
             << "\n";
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::PointerTypeNode& node)
{
    std::visit(*this, *node.baseType());
    m_Stream << "*";
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::StringLiteralNode& node)
{
    stream() << "String: "
             << std::quoted(node.value())
             << "\n";
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::TypeNode& node)
{
    m_Stream << node.name().lexeme;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::UnaryOperationNode& node)
{
    stream() << "Unary Operation: " << node.op().lexeme << "\n";

    m_Depth++;
    std::visit(*this, node.value());
    m_Depth--;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::VariableAccessNode& node)
{
    stream() << "var: "
             << node.getIdentifier().lexeme
             << "\n";
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::VariableAssignmentNode& node)
{
    stream() << "variable assignment:\n";

    m_Depth++;
    stream() << "name: " << std::quoted(node.getIdentifier().lexeme) << "\n";
    stream() << "value:\n";
    m_Depth--;

    m_Depth += 2;
    std::visit(*this, *node.getValue());
    m_Depth -= 2;
}

void Bardlang::Parsing::Passes::ASTPrinter::operator()(const Parsing::Nodes::VariableDeclarationNode& node)
{
    stream() << "variable declaration:\n";

    m_Depth++;
    stream() << "type: ";
    std::visit(*this, *node.type());
    m_Stream << "\n";

    stream() << "name: " << std::quoted(node.getIdentifier().lexeme) << "\n";
    stream() << "value:\n";
    m_Depth--;

    if (!node.getInitValue())
        return;

    m_Depth += 2;
    std::visit(*this, *node.getInitValue());
    m_Depth -= 2;
}
