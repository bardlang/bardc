/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Function Type class
*/

#include "Function.hpp"
#include <Bardlang/compiling.hpp>


Bardlang::Compiling::Types::Function::Function(std::unique_ptr<IType>&& ret, std::vector<std::unique_ptr<IType>>&& params) noexcept
    : m_Parameters(std::move(params))
    , m_ReturnType(std::move(ret))
    , m_TypeName()
{
    m_TypeName.append(m_ReturnType->name());

    m_TypeName += '(';
    for (const auto& param : m_Parameters)
        m_TypeName.append(param->name()).append(", ");
    if (!m_Parameters.empty())
        m_TypeName.resize(m_TypeName.size() - 2);
    m_TypeName += ')';
}

auto Bardlang::Compiling::Types::Function::clone() const -> std::unique_ptr<IType>
{
    std::vector<std::unique_ptr<IType>> clonedParams;
    clonedParams.reserve(m_Parameters.size());
    for (const auto& param : m_Parameters)
        clonedParams.push_back(param->clone());

    const IType* a = dynamic_cast<const IType*>(this);

    return std::make_unique<Function>(m_ReturnType->clone(), std::move(clonedParams));
}
