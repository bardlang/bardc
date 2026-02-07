/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler Visitor class
*/

#include "Visitor.hpp"
#include "../Context/Context.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Compiling::Visitor::Visitor(Context& context)
    : m_Context(context)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::BinaryOperationNode& node)
{
    visit(node.left());
    visit(node.right());

    Bytecode::OpCode opCode;

    switch (node.op().type) {
        case Bardlang::Lexing::TokenType::OP_ADD: opCode = Bytecode::OpCode::ADD; break;
        case Bardlang::Lexing::TokenType::OP_SUB: opCode = Bytecode::OpCode::SUB; break;
        case Bardlang::Lexing::TokenType::OP_MUL: opCode = Bytecode::OpCode::MUL; break;
        case Bardlang::Lexing::TokenType::OP_DIV: opCode = Bytecode::OpCode::DIV; break;
        case Bardlang::Lexing::TokenType::OP_MOD: opCode = Bytecode::OpCode::MOD; break;
        default: throw std::runtime_error("invalid operand type");  // FIXME
    }

    m_Context.writeByte((std::uint8_t)opCode);
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::ContainerNode& node)
{
    for (const auto& subNode : node) {
        visit(subNode);
    }
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FloatLiteralNode& node)
{
    m_Context.addConstant(node.value());
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionCallNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionDefinitionNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::IntegerLiteralNode& node)
{
    m_Context.addConstant((std::int64_t)node.value());
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StringLiteralNode& node)
{
    m_Context.addConstant(node.value());
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UnaryOperationNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAccessNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAssignmentNode& node)
{

}

void Bardlang::Compiling::Visitor::visit(const Parsing::Nodes::NodePtr& node)
{
    if (!node)
        return;

    return visit(*node);
}

void Bardlang::Compiling::Visitor::visit(const Parsing::Nodes::Node& node)
{
    return std::visit(*this, node);
}
