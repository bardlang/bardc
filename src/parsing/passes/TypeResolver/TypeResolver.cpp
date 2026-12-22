/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TypeResolver class
*/

#include "TypeResolver.hpp"
#include <Bardlang/parsing/nodes/raw.hpp>


Bardlang::Parsing::Passes::TypeResolver::TypeResolver(Utils::TypeMap&& types)
    : m_Types(std::move(types))
    , m_CurrentScope()
{
    if (m_Types.empty())
        m_Types.emplace();

    m_CurrentScope = m_Types.globalID();
}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Container& node)
{
    for (auto& childNode : node.nodes) {
        visit(childNode);
    }
}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::FunctionDefinition& node)
{
    auto oldScope = m_CurrentScope;

    node.scope = m_Types.emplace(m_CurrentScope);
    m_CurrentScope = node.scope;

    visit(node.definition);

    m_CurrentScope = oldScope;
}

void Bardlang::Parsing::Passes::TypeResolver::visit(std::unique_ptr<Nodes::Raw::Node>& node)
{
    if (!node)
        return;

    return visit(*node);
}

void Bardlang::Parsing::Passes::TypeResolver::visit(Nodes::Raw::Node& node)
{
    return std::visit(*this, node);
}
