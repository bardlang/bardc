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
    BardlangTypeIndex typeIndex = static_cast<BardlangTypeIndex>(std::max(left.index(), right.index()));
    BardlangType type = blTypeFromIndex(typeIndex);

    switch (node.op().type) {
        case Lexing::TokenType::OP_ADD: chunk.instructions.emit(opCodeAdd(typeIndex)); return type;
        case Lexing::TokenType::OP_SUB: chunk.instructions.emit(opCodeSub(typeIndex)); return type;
        case Lexing::TokenType::OP_MUL: chunk.instructions.emit(opCodeMul(typeIndex)); return type;
        case Lexing::TokenType::OP_DIV: chunk.instructions.emit(opCodeDiv(typeIndex)); return type;
        case Lexing::TokenType::OP_MOD: chunk.instructions.emit(opCodeMod(typeIndex)); return type;

        default: throw Exceptions::CompileError("wrong binary operation operator token");
    }
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::ContainerNode& node) -> Ret
{
    for (auto& subnode : node) {
        visit(subnode);
    }

    return BLNone{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FloatLiteralNode& node) -> Ret
{
    auto id = chunk.constants.emit(node.value());

    if (id <= UINT16_MAX) {
        chunk.instructions.emit(IR::OpCode::LOADCONST_64);
        chunk.instructions.emit(static_cast<std::uint16_t>(id));
    } else {
        chunk.instructions.emit(IR::OpCode::LOADCONSTLONG_64);
        chunk.instructions.emit(static_cast<std::uint64_t>(id));
    }

    return BLFloat64{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionCallNode& node) -> Ret
{
    return BLNone{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionDefinitionNode& node) -> Ret
{
    m_Context.newFunction(node.getName().lexeme);
    visit(node.getDefinition());

    return BLNone{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::IntegerLiteralNode& node) -> Ret
{
    auto id = chunk.constants.emit(node.value());

    if (id <= UINT16_MAX) {
        chunk.instructions.emit(IR::OpCode::LOADCONST_64);
        chunk.instructions.emit(static_cast<std::uint16_t>(id));
    } else {
        chunk.instructions.emit(IR::OpCode::LOADCONSTLONG_64);
        chunk.instructions.emit(static_cast<std::uint64_t>(id));
    }

    return BLInt64{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StringLiteralNode& node) -> Ret
{
    std::uint64_t length = node.value().length();
    auto id = chunk.constants.emit(length);
    for (std::uint64_t i = 0; i < length; i++) {
        chunk.constants.emit(node.value()[i]);
    }

    if (id <= UINT16_MAX) {
        chunk.instructions.emit(IR::OpCode::LOADCONST_PTR);
        chunk.instructions.emit(static_cast<std::uint16_t>(id));
    } else {
        chunk.instructions.emit(IR::OpCode::LOADCONSTLONG_PTR);
        chunk.instructions.emit(static_cast<std::uint64_t>(id));
    }

    return BLString{};
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UnaryOperationNode& node) -> Ret
{
    auto type = visit(node.value());
    auto typeIndex = static_cast<BardlangTypeIndex>(type.index());

    switch (node.op().type) {
        case Lexing::TokenType::OP_ADD: chunk.instructions.emit(opCodeAdd(typeIndex)); return type;
        case Lexing::TokenType::OP_SUB: chunk.instructions.emit(opCodeSub(typeIndex)); return type;
        case Lexing::TokenType::OP_NOT: throw Exceptions::CompileError("not (!) operation not implemented yet");

        default: throw Exceptions::CompileError("wrong binary operation operator token");
    }
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAccessNode& node) -> Ret
{
    auto id = chunk.variableId(node.getIdentifier().lexeme);
    auto type = chunk.variables[node.getIdentifier().lexeme];

    switch (id) {
        case 0: chunk.instructions.emit(IR::OpCode::LOADVAR_1); break;
        case 1: chunk.instructions.emit(IR::OpCode::LOADVAR_2); break;
        case 2: chunk.instructions.emit(IR::OpCode::LOADVAR_3); break;
        default:
            if (id <= UINT8_MAX) {
                chunk.instructions.emit(IR::OpCode::LOADVAR);
                chunk.instructions.emit(static_cast<std::uint8_t>(id));
            } else {
                chunk.instructions.emit(IR::OpCode::LOADVAR_LONG);
                chunk.instructions.emit(static_cast<std::uint32_t>(id));
            }
            break;
    }

    return type;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAssignmentNode& node) -> Ret
{
    if (!m_Context.types.contains(node.getType().lexeme))
        throw Exceptions::CompileError("unknown type name (line " + std::to_string(node.getType().line) + ":" + std::to_string(node.getType().col) + ")");

    auto& type = m_Context.types[node.getType().lexeme];
    chunk.variables[node.getIdentifier().lexeme] = type;

    if (!node.getInitValue())
        return BLNone{};

    auto id = chunk.variableId(node.getIdentifier().lexeme);

    visit(node.getInitValue());
    switch (id) {
        case 0: chunk.instructions.emit(IR::OpCode::STORVAR_1); break;
        case 1: chunk.instructions.emit(IR::OpCode::STORVAR_2); break;
        case 2: chunk.instructions.emit(IR::OpCode::STORVAR_3); break;
        default:
            if (id <= UINT8_MAX) {
                chunk.instructions.emit(IR::OpCode::STORVAR);
                chunk.instructions.emit(static_cast<std::uint8_t>(id));
            } else {
                chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
                chunk.instructions.emit(static_cast<std::uint32_t>(id));
            }
            break;
    }

    return BLNone{};
}

auto Bardlang::Compiling::Visitor::visit(const Parsing::Nodes::NodePtr& node) -> Ret
{
    if (!node)
        return BLNone{};

    return visit(*node);
}

auto Bardlang::Compiling::Visitor::visit(const Parsing::Nodes::Node& node) -> Ret
{
    return std::visit(*this, node);
}

auto Bardlang::Compiling::Visitor::opCodeAdd(BardlangTypeIndex type) -> IR::OpCode
{
    switch (type) {
        case BLTI_BOOL:
        case BLTI_CHAR:
        case BLTI_INT32:
        case BLTI_UINT32:
            return IR::OpCode::ADD_INT32;

        case BLTI_INT64:
        case BLTI_UINT64:
            return IR::OpCode::ADD_INT64;

        case BLTI_FLOAT32:
            return IR::OpCode::ADD_FLOAT32;

        case BLTI_FLOAT64:
            return IR::OpCode::ADD_FLOAT64;

        default: throw Exceptions::CompileError("invalid operand type for addition");
    }
}

auto Bardlang::Compiling::Visitor::opCodeSub(BardlangTypeIndex type) -> IR::OpCode
{
    std::uint8_t offset = static_cast<std::uint8_t>(opCodeAdd(type));
    std::uint8_t code   = static_cast<std::uint8_t>(IR::OpCode::SUB_INT32) + offset;

    return static_cast<IR::OpCode>(code);
}

auto Bardlang::Compiling::Visitor::opCodeMul(BardlangTypeIndex type) -> IR::OpCode
{
    std::uint8_t offset = static_cast<std::uint8_t>(opCodeAdd(type));
    std::uint8_t code   = static_cast<std::uint8_t>(IR::OpCode::MUL_INT32) + offset;

    return static_cast<IR::OpCode>(code);
}

auto Bardlang::Compiling::Visitor::opCodeDiv(BardlangTypeIndex type) -> IR::OpCode
{
    std::uint8_t offset = static_cast<std::uint8_t>(opCodeAdd(type));
    std::uint8_t code   = static_cast<std::uint8_t>(IR::OpCode::DIV_INT32) + offset;

    return static_cast<IR::OpCode>(code);
}

auto Bardlang::Compiling::Visitor::opCodeMod(BardlangTypeIndex type) -> IR::OpCode
{
    std::uint8_t offset = static_cast<std::uint8_t>(opCodeAdd(type));
    std::uint8_t code   = static_cast<std::uint8_t>(IR::OpCode::MOD_INT32) + offset;

    return static_cast<IR::OpCode>(code);
}
