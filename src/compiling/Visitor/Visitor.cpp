/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler Visitor class
*/

#include "Visitor.hpp"
#include <Bardlang/exceptions.hpp>
#include <Bardlang/compiling.hpp>
#include <Bardlang/parsing.hpp>
#include <IR/bytecode.hpp>


#define m_Chunk m_Context.currentChunk()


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
        case Lexing::TokenType::OP_ADD: m_Chunk.instructions.emit(resultType->addInstr()); return resultType;
        case Lexing::TokenType::OP_SUB: m_Chunk.instructions.emit(resultType->subInstr()); return resultType;
        case Lexing::TokenType::OP_MUL: m_Chunk.instructions.emit(resultType->mulInstr()); return resultType;
        case Lexing::TokenType::OP_DIV: m_Chunk.instructions.emit(resultType->divInstr()); return resultType;
        case Lexing::TokenType::OP_MOD: m_Chunk.instructions.emit(resultType->modInstr()); return resultType;

        default: throw Exceptions::CompileError("wrong binary operation operator token");
    }
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::ContainerNode& node) -> Ret
{
    for (auto& subnode : node) {
        try {
            visit(subnode);
        } catch (const Exceptions::RecoverableError& err) {
            m_Context.errors.emitError(err);
        }
    }

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FloatLiteralNode& node) -> Ret
{
    auto blValue = std::make_unique<Types::Float32>();
    blValue->setConstantValue(node.value());
    std::size_t addr = m_Chunk.constants.emit<float>(node.value());

    loadConstant(addr, *blValue);

    return blValue;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionCallNode& node) -> Ret
{
    auto value = visit(node.getFnc());

    if (!value->isCallable())
        throw Exceptions::CompileError("attempted to call a non-callable value");

    if (value->isCompileConstant()) {
        const IR::FunctionReference* ref = reinterpret_cast<const IR::FunctionReference*>(value->constantValue());

        m_Chunk.instructions.emit(IR::OpCode::INVOKESTATIC);
        m_Chunk.instructions.emit<std::uint8_t>(ref->chunk);
    } else {
        m_Chunk.instructions.emit(IR::OpCode::INVOKEDYNAMIC);
    }

    return nullptr;  // TODO: replace with return type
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
    std::size_t addr = m_Chunk.constants.emit<std::uint32_t>(node.value());

    loadConstant(addr, *blValue);

    return blValue;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StringLiteralNode& node) -> Ret
{
    return nullptr;
    // std::uint64_t length = node.value().length();
    // auto id = m_Chunk.constants.emit(length);
    // for (std::uint64_t i = 0; i < length; i++) {
    //     m_Chunk.constants.emit(node.value()[i]);
    // }

    // if (id <= UINT16_MAX) {
    //     m_Chunk.instructions.emit(IR::OpCode::LOADCONST_PTR);
    //     m_Chunk.instructions.emit(static_cast<std::uint16_t>(id));
    // } else {
    //     m_Chunk.instructions.emit(IR::OpCode::LOADCONSTLONG_PTR);
    //     m_Chunk.instructions.emit(static_cast<std::uint64_t>(id));
    // }

    // return BLString{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UnaryOperationNode& node) -> Ret
{
    return nullptr;
    // auto type = visit(node.value());
    // auto typeIndex = static_cast<BardlangTypeIndex>(type.index());

    // switch (node.op().type) {
    //     case Lexing::TokenType::OP_ADD: m_Chunk.instructions.emit(opCodeAdd(typeIndex)); return type;
    //     case Lexing::TokenType::OP_SUB: m_Chunk.instructions.emit(opCodeSub(typeIndex)); return type;
    //     case Lexing::TokenType::OP_NOT: throw Exceptions::CompileError("not (!) operation not implemented yet");

    //     default: throw Exceptions::CompileError("wrong binary operation operator token");
    // }
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAccessNode& node) -> Ret
{
    auto variable = m_Context.getVariable(node.getIdentifier().lexeme);
    if (variable.id == variable.NO_ID)
        return variable.value.clone();

    if (variable.id <= UINT8_MAX) {
        m_Chunk.instructions.emit(IR::OpCode::LOADVAR);
        m_Chunk.instructions.emit(static_cast<std::uint8_t>(variable.id));
    } else {
        m_Chunk.instructions.emit(IR::OpCode::LOADVAR_LONG);
        m_Chunk.instructions.emit(static_cast<std::uint16_t>(variable.id));
    }

    return variable.value.clone();
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAssignmentNode& node) -> Ret
{
    auto variable = m_Context.getVariable(node.getIdentifier());
    if (variable.id == variable.NO_ID)
        throw Exceptions::ConstVariableAssignmentError(node.getIdentifier());

    auto newValue = visit(node.getValue());
    // FIXME: ensure newValue matches type or do automatic type promotion

    if (variable.id <= UINT8_MAX) {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR);
        m_Chunk.instructions.emit(static_cast<std::uint8_t>(variable.id));
        m_Chunk.instructions.emit(static_cast<std::uint16_t>(newValue->size()));
    } else {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(variable.id));
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(newValue->size()));
    }

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableDeclarationNode& node) -> Ret
{
    auto blValue = m_Context.types.create(node.getType().lexeme);
    if (!blValue)
        throw Exceptions::UnknownTypeException(node.getType());

    auto variable = m_Chunk.setVariable(node.getIdentifier().lexeme, std::move(blValue));
    if (!variable) {
        // Variable exists already
        // FIXME: add error handling
    }

    if (!node.getInitValue())
        return nullptr;

    auto blInitType = visit(node.getInitValue());
    // FIXME: ensure blInitType matches blValue or do automatic type promotion

    if (variable->id <= UINT8_MAX) {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR);
        m_Chunk.instructions.emit(static_cast<std::uint8_t>(variable->id));
        m_Chunk.instructions.emit(static_cast<std::uint16_t>(blInitType->size()));
    } else {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(variable->id));
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(blInitType->size()));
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
    if (address <= UINT16_MAX && value.size() <= UINT16_MAX) {
        m_Chunk.instructions.emit(IR::OpCode::LOADCONST);
        m_Chunk.instructions.emit<std::uint16_t>(value.size());
        m_Chunk.instructions.emit<std::uint16_t>(address);
    } else {
        m_Chunk.instructions.emit(IR::OpCode::LOADCONST_LONG);
        m_Chunk.instructions.emit<std::uint32_t>(value.size());
        m_Chunk.instructions.emit<std::uint32_t>(address);
    }
}
