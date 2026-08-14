/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Function class
*/

#include "Function.hpp"
#include <Bardlang/compiling/types.hpp>


Bardlang::Compiling::Function::Function()
    : m_ChunkID()
    , m_Parameters()
    , m_Type()
{

}

Bardlang::Compiling::Function::Builder::Builder()
    : m_PartialFnc()
{

}

auto Bardlang::Compiling::Function::Builder::setChunkID(std::size_t id) && -> Builder&&
{
    m_PartialFnc.m_ChunkID = id;
    return std::move(*this);
}

auto Bardlang::Compiling::Function::Builder::setReturnType(std::unique_ptr<IType>&& type) && -> Builder&&
{
    m_ReturnType = std::move(type);
    return std::move(*this);
}

auto Bardlang::Compiling::Function::Builder::addParameter(std::unique_ptr<IType>&& type, Lexing::Token name) && -> Builder&&
{
    auto& param = m_PartialFnc.m_Parameters.emplace_back();

    param.type = std::move(type);
    param.name = std::move(name);

    return std::move(*this);
}

auto Bardlang::Compiling::Function::Builder::setParameters(std::vector<Parameter>&& params) && -> Builder&&
{
    m_PartialFnc.m_Parameters = std::move(params);
    return std::move(*this);
}

auto Bardlang::Compiling::Function::Builder::build() && -> Function
{
    std::vector<std::unique_ptr<IType>> typeParams;
    typeParams.reserve(m_PartialFnc.m_Parameters.size());
    for (const auto& param : m_PartialFnc.m_Parameters) {
        typeParams.push_back(param.type->clone());
    }

    m_PartialFnc.m_Type = std::make_unique<Types::FunctionRef>(
        std::move(m_ReturnType),
        std::move(typeParams)
    );

    return std::move(m_PartialFnc);
}
