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

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::BinaryOperation& node) -> Ret
{
    auto left  = visit(node.lhs);
    auto right = visit(node.rhs);

    std::unique_ptr<IType> resultType;

    switch (node.op.type) {
        case Lexing::TokenType::OP_ADD: resultType = left->emitAdd(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_SUB: resultType = left->emitSub(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_MUL: resultType = left->emitMul(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_DIV: resultType = left->emitDiv(*right, m_Chunk.instructions); break;
        case Lexing::TokenType::OP_MOD: resultType = left->emitMod(*right, m_Chunk.instructions); break;

        default: throw Exceptions::CompilerException("unknown binary operator token");
    }

    if (!resultType)
        throw Exceptions::UnsupportedOperationException(node.op.source, node.op.lexeme, left->name(), right->name());

    return resultType;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::Container& container) -> Ret
{
    std::unique_ptr<IType> statementResult;

    for (auto& node: container.nodes) {
        try {
            statementResult = visit(node);
        } catch (const Exceptions::RecoverableException& err) {
            m_Context.errors.emitError();
        }

        if (!statementResult)
            continue;

        // Statements shouldn't yield any values.
        // If a statement does yield a value, then
        // it should get discarded, so as to not
        // clog up the value stack.

        if (statementResult->size() == 0) {
            // nothing was pushed
            statementResult = nullptr;
            continue;
        }

        if (statementResult->size() < UINT16_MAX) {
            m_Chunk.instructions.emit(IR::OpCode::POP);
            m_Chunk.instructions.emit<std::uint16_t>(statementResult->size());
        } else {
            m_Chunk.instructions.emit(IR::OpCode::POP_LONG);
            m_Chunk.instructions.emit<std::uint32_t>(statementResult->size());
        }
    }

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::DynamicFunctionCall& node) -> Ret
{
    // add arguments to value stack first
    std::vector<std::unique_ptr<IType>> arguments;
    arguments.reserve(node.arguments.size());

    for (std::size_t i = 0; i < node.arguments.size(); i++) {
        arguments.push_back(visit(node.arguments[i]));
    }

    // visit function to able to invoke it
    auto fncType = visit(node.function);
    auto fnc = dynamic_cast<ICallableType*>(fncType.get());
    if (!fnc)
        throw Exceptions::UnsupportedOperationException({ 0, 1 }, "invoke", fncType->name());

    if (arguments.size() != fnc->params().size())
        throw Exceptions::CompilerException("argument count mismatch");  // TODO: better error message

    for (std::size_t i = 0; i < arguments.size(); i++) {
        if (arguments[i]->matches(*fnc->params()[i]))
            continue;
        throw Exceptions::CompilerException("invalid argument");  // TODO: type error
    }

    m_Chunk.instructions.emit(IR::OpCode::INVOKEDYNAMIC);

    return fnc->returnType().clone();
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::Float32Literal& node) -> Ret
{
    auto blValue = std::make_unique<Types::Float32>();
    blValue->setConstantValue(node.value());
    std::size_t addr = m_Chunk.constants.emit<float>(node.value());

    loadConstant(addr, *blValue);

    return blValue;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FloatCast& node) -> Ret
{
    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::FunctionDefinition& node) -> Ret
{
    // parameters
    std::vector<Function::Parameter> params;
    params.reserve(node.parameters.size());
    for (const auto& param : node.parameters)
        params.emplace_back( visit(param.type), param.name );

    // return type
    auto returnType = visit(node.returnType);

    m_Context.newFunction(node.name.lexeme, std::move(returnType), std::move(params));

    // load parameter instructions
    for (const auto& param : node.parameters) {
        auto paramVariable = m_Chunk.setVariable(param.name.lexeme, visit(param.type));

        if (!paramVariable)
            throw Exceptions::RedeclaredSymbolException(param.name);

        storeVariable(*paramVariable);
    }

    // function body
    visit(node.definition);

    // TODO: add IR::OpCode::RETURN if it wasn't already

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::Int32Literal& node) -> Ret
{
    auto blValue = std::make_unique<Types::Int32>();
    blValue->setConstantValue(node.value());
    std::size_t addr = m_Chunk.constants.emit<std::int32_t>(node.value());

    loadConstant(addr, *blValue);

    return blValue;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::IntCast& node) -> Ret
{
    return nullptr;
}

// auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::PointerType& node) -> Ret
// {
//     auto baseType = visit(node.baseType);

//     return std::make_unique<Types::Pointer>(std::move(baseType));
// }

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::Return& node) -> Ret
{
    visit(node.value);
    m_Chunk.instructions.emit(IR::OpCode::RETURN);
    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StaticFunctionCall& node) -> Ret
{
    // the invoked name name is guaranteed
    // to be a valid /function/ (not variable),
    // so we may skip looking up variables and
    // skip directly to `getFunction()`.
    auto& fnc = m_Context.getFunction(node.function);

    if (node.arguments.size() != fnc.parameters().size())
        throw Exceptions::CompilerException("argument count mismatch");  // TODO: better error message

    for (std::size_t i = 0; i < node.arguments.size(); i++) {
        auto argument = visit(node.arguments[i]);
        if (argument->matches(*fnc.parameters()[i].type))
            continue;
        throw Exceptions::CompilerException("invalid argument type");  // TODO: better error message
    }

    m_Chunk.instructions.emit(IR::OpCode::INVOKESTATIC);
    m_Chunk.instructions.emit<std::uint8_t>(fnc.chunk());

    return fnc.returnType().clone();
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::StringLiteral& node) -> Ret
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

// auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::Type& node) -> Ret
// {
//     auto type = m_Context.types.create(node.name.lexeme);

//     if (!type)
//         throw Exceptions::UnknownTypeException(node.name);

//     return type;
// }

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UintCast& node) -> Ret
{
    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::UnaryOperation& node) -> Ret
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

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAccess& node) -> Ret
{
    auto variable = m_Context.getVariable(node.identifier);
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

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableAssignment& node) -> Ret
{
    auto variable = m_Context.getVariable(node.identifier);
    if (variable.id == variable.NO_ID)
        throw Exceptions::IllegalWriteException(node.identifier.source);

    auto newValue = visit(node.value);
    if (!variable.value.matches(*newValue)) {
        bool success = newValue->emitCast(variable.value, m_Chunk.instructions);
        if (!success)
            throw Exceptions::UnsupportedConversionException(node.identifier.source, variable.value.name(), newValue->name());
    }

    storeVariable(variable);

    return nullptr;
}

auto Bardlang::Compiling::Visitor::operator()(const Parsing::Nodes::VariableDeclaration& node) -> Ret
{
    auto declType = visit(node.type);

    if (declType->size() == 0) {
        Exceptions::CompilerException exception("attempted to declare a variable with incomplete type " + std::string(declType->name()));
        throw exception;
    }

    auto variable = m_Chunk.setVariable(node.identifier.lexeme, std::move(declType));
    if (!variable)
        throw Exceptions::RedeclaredSymbolException(node.identifier);

    if (!node.initValue)
        return nullptr;

    auto initType = visit(node.initValue);
    if (!variable->value.matches(*initType)) {
        bool success = initType->emitCast(variable->value, m_Chunk.instructions);
        if (!success)
            throw Exceptions::UnsupportedConversionException(node.identifier.source, variable->value.name(), initType->name());
    }

    storeVariable(*variable);

    return nullptr;
}

auto Bardlang::Compiling::Visitor::visit(const std::unique_ptr<Parsing::Nodes::Node>& node) -> Ret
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

void Bardlang::Compiling::Visitor::storeVariable(const VariableRef& variable)
{
    if (variable.id <= UINT8_MAX) {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR);
        m_Chunk.instructions.emit(static_cast<std::uint8_t>(variable.id));
        m_Chunk.instructions.emit(static_cast<std::uint16_t>(variable.value.size()));
    } else {
        m_Chunk.instructions.emit(IR::OpCode::STORVAR_LONG);
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(variable.id));
        m_Chunk.instructions.emit(static_cast<std::uint32_t>(variable.value.size()));
    }
}
