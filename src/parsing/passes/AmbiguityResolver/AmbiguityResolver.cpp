/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguityResolver class
*/

#include "AmbiguityResolver.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Passes::AmbiguityResolver::AmbiguityResolver(const Utils::TypeMap& types, Utils::ErrorContainer& errors) noexcept
    : m_Current(nullptr)
    , m_ErrorContainer(errors)
    , m_Types(types)
    , m_CurrentScope(m_Types.globalID())
{

}

void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::Raw::AmbiguousSymbolStatement& node)
{
    // If the first token isn't a type, the
    // resulting statement is an expression statement,
    // and thus a variable declaration and function
    // definition can be excluded without a doubt.
    if (!m_Types.contains(m_CurrentScope, node.statement[0])) {
        *m_Current = node.resolveAsOperation(m_ErrorContainer);
        return;
    }

    *m_Current = node.mayBeFunction()
        ? node.resolveAsFunctionDefinition(m_ErrorContainer)
        : node.resolveAsDeclaration(m_ErrorContainer);
}
void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::Raw::Container& node)
{
    for (auto& childNode : node.nodes) {
        visit(childNode);
    }
}

void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::Raw::FunctionDefinition& node)
{
    auto oldScope = m_CurrentScope;

    m_CurrentScope = node.scope;
    visit(node.definition);
    m_CurrentScope = oldScope;
}

void Bardlang::Parsing::Passes::AmbiguityResolver::visit(RawNode& node)
{
    m_Current = &node;
    std::visit(*this, *node);
}
