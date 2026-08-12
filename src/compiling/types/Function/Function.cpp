/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Function Type class
*/

#include "Function.hpp"
#include <Bardlang/compiling.hpp>


Bardlang::Compiling::Types::Function::Function() noexcept
    : m_CompileTimeFunction{ 0, DYNAMIC_CHUNK_ID, { 0 } }
    , m_Parameters()
    , m_ReturnType()
{

}

void Bardlang::Compiling::Types::Function::setCompileFunction(const IR::FunctionReference& fnc) noexcept
{
    m_CompileTimeFunction = fnc;
}

void Bardlang::Compiling::Types::Function::addParameter(std::unique_ptr<IType>&& type, std::string&& name)
{
    m_Parameters.emplace_back(std::move(type), std::move(name));
}

void Bardlang::Compiling::Types::Function::setReturnType(std::unique_ptr<IType>&& type) noexcept
{
    m_ReturnType = std::move(type);
}

auto Bardlang::Compiling::Types::Function::emitInvoke(std::span<const std::unique_ptr<Parsing::Nodes::Node>> args, NodePushFnc pushArg, DataPool& instructions) const noexcept -> std::unique_ptr<IType>
{
    for (const auto& arg : args) {
        // TODO: match returned type with defined parameter types
        pushArg(arg);
    }

    // invokedynamic not supported yet (need more bookkeeping)
    if (!isCompileConstant())
        return nullptr;

    instructions.emit(IR::OpCode::INVOKESTATIC);
    instructions.emit<std::uint8_t>(m_CompileTimeFunction.chunk);

    return m_ReturnType->clone();
}

auto Bardlang::Compiling::Types::Function::clone() const -> std::unique_ptr<IType>
{
    auto clone = std::make_unique<Function>();

    clone->m_CompileTimeFunction = m_CompileTimeFunction;
    for (const auto& param : m_Parameters)
        clone->m_Parameters.emplace_back(param.first->clone(), param.second);
    clone->m_ReturnType = m_ReturnType ? m_ReturnType->clone() : nullptr;

    return clone;
}
