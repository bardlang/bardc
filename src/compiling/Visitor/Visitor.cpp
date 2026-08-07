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

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::AmbiguousSymbolStatementNode& node) -> Ret
{
    auto isVariable = m_Context.variableExists(node.typeIdentifier().lexeme);

    return isVariable
        ? visit(node.resolveAsOperation())
        : visit(node.resolveAsDeclaration());
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::BinaryOperationNode& node) -> Ret
{
    auto left  = visit(node.left());
    auto right = visit(node.right());

    std::unique_ptr<IType> resultType;

    switch (node.op().type) {
        case Lexing::TokenType::OP_ADD: resultType = left->emitAdd(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_SUB: resultType = left->emitSub(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_MUL: resultType = left->emitMul(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_DIV: resultType = left->emitDiv(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_MOD: resultType = left->emitMod(*right, m_Chunk.instructions); break;

        default: throw Exceptions::CompilerException("unknown binary operator token");
    }

    if (!resultType)
        throw Exceptions::UnsupportedOperationException(node.op().source, node.op().lexeme, left->name(), right->name());

    return resultType;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::ContainerNode& node) -> Ret
{
    for (auto& subnode : node) {
        try {
            visit(subnode);
        } catch (const Exceptions::RecoverableException& err) {
            m_Context.errors.emitError();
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

    auto returnType = value->emitInvoke(
        node.getArgs(),
        [&](const Parsing::Nodes::NodePtr& node){ return visit(node); },
        m_Chunk.instructions
    );

    if (!returnType)
        throw Exceptions::UnsupportedOperationException({ 0, 1 }, "invoke", value->name());  // FIXME: SourceInfo

    return returnType;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionDefinitionNode& node) -> Ret
{
    auto returnType = m_Context.types.create(node.getType().lexeme);
    if (!returnType)
        throw Exceptions::UnknownTypeException(node.getType());

    m_Context.newFunction(node.getName().lexeme, std::move(returnType));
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

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::PointerTypeNode& node) -> Ret
{
    auto baseType = visit(node.baseType());

    return std::make_unique<Types::Pointer>(std::move(baseType));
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

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::TypeNode& node) -> Ret
{
    auto type = m_Context.types.create(node.name().lexeme);

    if (!type)
        throw Exceptions::UnknownTypeException(node.name());

    return type;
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
    auto variable = m_Context.getVariable(node.getIdentifier());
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
        throw Exceptions::IllegalWriteException(node.getIdentifier().source);

    auto newValue = visit(node.getValue());
    if (!variable.value.matches(*newValue)) {
        bool success = newValue->emitCast(variable.value, m_Chunk.instructions);
        if (!success)
            throw Exceptions::UnsupportedConversionException(node.getIdentifier().source, variable.value.name(), newValue->name());
    }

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
    auto declType = visit(node.type());

    if (declType->size() == 0) {
        Exceptions::CompilerException exception("attempted to declare a variable with incomplete type " + std::string(declType->name()));
        throw exception;
    }

    auto variable = m_Chunk.setVariable(node.getIdentifier().lexeme, std::move(declType));
    if (!variable)
        throw Exceptions::RedeclaredSymbolException(node.getIdentifier());

    if (!node.getInitValue())
        return nullptr;

    auto initType = visit(node.getInitValue());
    if (!variable->value.matches(*initType)) {
        bool success = initType->emitCast(variable->value, m_Chunk.instructions);
        if (!success)
            throw Exceptions::UnsupportedConversionException(node.getIdentifier().source, variable->value.name(), initType->name());
    }

    if (variable->id <= UINT8_MAX) {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR);
        m_Chunk.instructions.emit(static_cast<std::uint8_t>(variable->id));
        m_Chunk.instructions.emit(static_cast<std::uint16_t>(initType->size()));
    } else {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(variable->id));
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(initType->size()));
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

void Bardlang::Compiling::Visitor::loadConstant(std::size_t address, const IType& value)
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
