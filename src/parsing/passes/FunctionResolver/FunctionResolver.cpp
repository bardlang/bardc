/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** FunctionResolver class
*/

#include "FunctionResolver.hpp"
#include <Bardlang/parsing.hpp>
#include <Bardlang/types.hpp>


Bardlang::Parsing::Passes::FunctionResolver::FunctionResolver(Utils::TypeMap&& functions, const Utils::TypeMap& types)
    : m_Functions(std::move(functions))
    , m_Types(types)
    , m_CurrentScope()
{
    if (m_Functions.empty())
        m_Functions.emplace();
}

void Bardlang::Parsing::Passes::FunctionResolver::operator()(Nodes::Raw::Container& node)
{
    for (auto& childNode : node.nodes) {
        visit(childNode);
    }
}

void Bardlang::Parsing::Passes::FunctionResolver::operator()(Nodes::Raw::FunctionDefinition& node)
{
    auto fnc = std::make_unique<Types::Function>(getType(node.returnType));
    for (auto& param : node.parameters) {
        fnc->addParameter(getType(param.type));
    }

    m_Functions[m_CurrentScope][node.name.lexeme] = std::move(fnc);

    auto oldScope = m_CurrentScope;
    m_CurrentScope = node.scope;
    m_Functions.emplace(m_CurrentScope);

    visit(node.definition);  // functions can be defined inside of functions

    m_CurrentScope = oldScope;
}

void Bardlang::Parsing::Passes::FunctionResolver::visit(std::unique_ptr<Nodes::Raw::Node>& node)
{
    if (!node)
        return;

    return visit(*node);
}

void Bardlang::Parsing::Passes::FunctionResolver::visit(Nodes::Raw::Node& node)
{
    return std::visit(*this, node);
}

auto Bardlang::Parsing::Passes::FunctionResolver::getType(std::unique_ptr<Nodes::Raw::Node>& node) const -> std::unique_ptr<Types::IType>
{
    return std::visit(TransformType(m_Types, m_CurrentScope), *node);
}
