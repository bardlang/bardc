/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Function type
*/

#include "Function.hpp"


Bardlang::Types::Function::Function(std::unique_ptr<IType>&& returnType)
    : m_ReturnType(std::move(returnType))
    , m_Parameters()
    , m_Name(std::string(m_ReturnType->name()).append("()"))
{

}

void Bardlang::Types::Function::addParameter(std::unique_ptr<IType>&& param)
{
    m_Parameters.push_back(std::move(param));

    m_Name.pop_back();  // remove end parenthesis
    m_Name
        .append(m_Parameters.size() > 1 ? ", " : "")
        .append(m_Parameters.back()->name())
        .append(")");
}

auto Bardlang::Types::Function::clone() const -> std::unique_ptr<IType>
{
    auto fnc = std::make_unique<Function>(m_ReturnType->clone());
    for (const auto& param : m_Parameters) {
        fnc->addParameter(param->clone());
    }
    return fnc;
}
