/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler Visitor class
*/

#include "Visitor.hpp"
#include <Bardlang/compiling.hpp>
#include <Bardlang/parsing.hpp>
#include <IR/bytecode.hpp>


#define chunk m_Context.currentChunk()


Bardlang::Compiling::Visitor::Visitor(Context& context)
    : m_Context(context)
{

}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::BinaryOperationNode& node) -> Ret
{
    auto left  = visit(node.left());
    auto right = visit(node.right());

    // Promote result type to "highest"
    // type of both operands
    auto resultType = left->promotionLevel() >= right->promotionLevel()
        ? left->clone()
        : right->clone();

    switch (node.op().type) {
        case Lexing::TokenType::OP_ADD: chunk.instructions.emit(resultType->addInstr()); return resultType;
        case Lexing::TokenType::OP_SUB: chunk.instructions.emit(resultType->subInstr()); return resultType;
        case Lexing::TokenType::OP_MUL: chunk.instructions.emit(resultType->mulInstr()); return resultType;
        case Lexing::TokenType::OP_DIV: chunk.instructions.emit(resultType->divInstr()); return resultType;
        case Lexing::TokenType::OP_MOD: chunk.instructions.emit(resultType->modInstr()); return resultType;

        default: throw Exceptions::CompileError("wrong binary operation operator token");
    }
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::ContainerNode& node) -> Ret
{
    for (auto& subnode : node) {
        visit(subnode);
    }

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FloatLiteralNode& node) -> Ret
{
    auto blValue = std::make_unique<Types::Float32>();
    blValue->setConstantValue(node.value());
    std::size_t addr = chunk.constants.emit<float>(node.value());

    loadConstant(addr, *blValue);

    return blValue;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionCallNode& node) -> Ret
{
    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionDefinitionNode& node) -> Ret
{
    m_Context.newFunction(node.getName().lexeme);
    visit(node.getDefinition());

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::IntegerLiteralNode& node) -> Ret
{
    auto blValue = std::make_unique<Types::Int32>();
    blValue->setConstantValue(node.value());
    std::size_t addr = chunk.constants.emit<std::uint32_t>(node.value());

    loadConstant(addr, *blValue);

    return blValue;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StringLiteralNode& node) -> Ret
{
    return nullptr;
    // std::uint64_t length = node.value().length();
    // auto id = chunk.constants.emit(length);
    // for (std::uint64_t i = 0; i < length; i++) {
    //     chunk.constants.emit(node.value()[i]);
    // }

    // if (id <= UINT16_MAX) {
    //     chunk.instructions.emit(IR::OpCode::LOADCONST_PTR);
    //     chunk.instructions.emit(static_cast<std::uint16_t>(id));
    // } else {
    //     chunk.instructions.emit(IR::OpCode::LOADCONSTLONG_PTR);
    //     chunk.instructions.emit(static_cast<std::uint64_t>(id));
    // }

    // return BLString{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UnaryOperationNode& node) -> Ret
{
    return nullptr;
    // auto type = visit(node.value());
    // auto typeIndex = static_cast<BardlangTypeIndex>(type.index());

    // switch (node.op().type) {
    //     case Lexing::TokenType::OP_ADD: chunk.instructions.emit(opCodeAdd(typeIndex)); return type;
    //     case Lexing::TokenType::OP_SUB: chunk.instructions.emit(opCodeSub(typeIndex)); return type;
    //     case Lexing::TokenType::OP_NOT: throw Exceptions::CompileError("not (!) operation not implemented yet");

    //     default: throw Exceptions::CompileError("wrong binary operation operator token");
    // }
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAccessNode& node) -> Ret
{
    auto id = chunk.variableId(node.getIdentifier().lexeme);
    auto& type = chunk.variables[node.getIdentifier().lexeme];

    if (id <= UINT8_MAX) {
        chunk.instructions.emit(IR::OpCode::LOADVAR);
        chunk.instructions.emit(static_cast<std::uint8_t>(id));
    } else {
        chunk.instructions.emit(IR::OpCode::LOADVAR_LONG);
        chunk.instructions.emit(static_cast<std::uint16_t>(id));
    }

    return type->clone();
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAssignmentNode& node) -> Ret
{
    // auto variable = m_Context.getVariable(node.getIdentifier());
    // if (!variable)
    //     throw Exceptions::UndeclaredVariableException(node.getIdentifier());

    // auto newValue = visit(node.getValue());
    // // FIXME: ensure newValue matches type or do automatic type promotion

    // if (variable->id <= UINT8_MAX) {
    //     chunk.instructions.emit(IR::OpCode::STORVAR);
    //     chunk.instructions.emit(static_cast<std::uint8_t>(variable->id));
    //     chunk.instructions.emit(static_cast<std::uint16_t>(newValue->size()));
    // } else {
    //     chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
    //     chunk.instructions.emit(static_cast<std::uint32_t>(variable->id));
    //     chunk.instructions.emit(static_cast<std::uint32_t>(newValue->size()));
    // }

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableDeclarationNode& node) -> Ret
{
    auto blValue = m_Context.types.create(node.getType().lexeme);
    if (!blValue)
        throw Exceptions::CompileError("unknown type name (line " + std::to_string(node.getType().line) + ":" + std::to_string(node.getType().col) + ")");

    // chunk.variables[node.getIdentifier().lexeme] = std::move(blValue);
    auto [variable, success] = chunk.variables.emplace(node.getIdentifier().lexeme, std::move(blValue));
    if (!success) {
        // Variable exists already
        // FIXME: add error handling
    }

    if (!node.getInitValue())
        return nullptr;

    auto variableId = std::distance(variable, chunk.variables.end());

    auto blInitType = visit(node.getInitValue());
    // FIXME: ensure blInitType matches blValue or do automatic type promotion

    if (variableId <= UINT8_MAX) {
        chunk.instructions.emit(IR::OpCode::STORVAR);
        chunk.instructions.emit(static_cast<std::uint8_t>(variableId));
        chunk.instructions.emit(static_cast<std::uint16_t>(blInitType->size()));
    } else {
        chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
        chunk.instructions.emit(static_cast<std::uint32_t>(variableId));
        chunk.instructions.emit(static_cast<std::uint32_t>(blInitType->size()));
    }

    return nullptr;
}

auto Bardlang::Compiling::Visitor::visit(const Parsing::Nodes::NodePtr& node) -> Ret
{
    if (!node)
        return nullptr;

    return visit(*node);
}

auto Bardlang::Compiling::Visitor::visit(const Parsing::Nodes::Node& node) -> Ret
{
    return std::visit(*this, node);
}

void Bardlang::Compiling::Visitor::loadConstant(std::size_t address, const IBardlangType& value)
{
    if (address <= UINT16_MAX) {
        chunk.instructions.emit(IR::OpCode::LOADCONST);
        chunk.instructions.emit<std::uint16_t>(value.size());
        chunk.instructions.emit<std::uint16_t>(address);
    } else {
        chunk.instructions.emit(IR::OpCode::LOADCONST_LONG);
        chunk.instructions.emit<std::uint32_t>(value.size());
        chunk.instructions.emit<std::uint32_t>(address);
    }
}
