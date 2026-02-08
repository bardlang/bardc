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
#include <IR/bytecode.hpp>


Bardlang::Compiling::Visitor::Visitor(Context& context)
    : m_Context(context)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::BinaryOperationNode& node)
{
    visit(node.left());
    visit(node.right());

    IR::OpCode opCode;

    switch (node.op().type) {
        case Bardlang::Lexing::TokenType::OP_ADD: opCode = IR::OpCode::ADD; break;
        case Bardlang::Lexing::TokenType::OP_SUB: opCode = IR::OpCode::SUB; break;
        case Bardlang::Lexing::TokenType::OP_MUL: opCode = IR::OpCode::MUL; break;
        case Bardlang::Lexing::TokenType::OP_DIV: opCode = IR::OpCode::DIV; break;
        case Bardlang::Lexing::TokenType::OP_MOD: opCode = IR::OpCode::MOD; break;
        default: throw std::runtime_error("invalid operand type");  // FIXME
    }

    m_Context.write(opCode);
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::ContainerNode& node)
{
    m_Context.pushStack();
    m_Context.write(IR::OpCode::PUSH_STACK);
    std::size_t variableCountPos = m_Context.getPosition();
    m_Context.write((std::uint32_t)0);

    for (const auto& subNode : node) {
        visit(subNode);
    }

    // Update variable count
    m_Context.writeAt(m_Context.stack().getVariableCount(), variableCountPos);

    m_Context.write(IR::OpCode::POP_STACK);
    m_Context.popStack();
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FloatLiteralNode& node)
{
    std::uint64_t index = m_Context.addConstant(node.value());
    loadConst(index);
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionCallNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionDefinitionNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::IntegerLiteralNode& node)
{
    std::uint64_t index = m_Context.addConstant((std::int64_t)node.value());
    loadConst(index);
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StringLiteralNode& node)
{
    std::uint64_t index = m_Context.addConstant(node.value());
    loadConst(index);
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UnaryOperationNode& node)
{

}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAccessNode& node)
{
    std::uint32_t id = m_Context.stack().getVariableId(node.getIdentifier().lexeme);

    m_Context.write(IR::OpCode::LOAD_VARIABLE);
    m_Context.write(id);
}

void Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAssignmentNode& node)
{
    std::uint32_t id = m_Context.stack().declareVariable(node.getIdentifier().lexeme);

    // since the amount of variables
    // is constant after compilation,
    // variables are already declared at runtime.
    // As such, declaring a variable
    // with no init value doesn't generate any
    // instructions at runtime.

    if (!node.getInitValue())
        return;

    visit(*node.getInitValue());
    m_Context.write(IR::OpCode::STORE_VARIABLE);
    m_Context.write(id);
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

void Bardlang::Compiling::Visitor::loadConst(std::uint64_t index)
{
    if (index > UINT8_MAX) {
        m_Context.write(IR::OpCode::LOAD_CONST_LONG);
        m_Context.write(index);
    } else {
        m_Context.write(IR::OpCode::LOAD_CONST);
        m_Context.write((std::uint8_t)index);
    }
}
