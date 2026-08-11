/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguityResolver class
*/

#include "AmbiguityResolver.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Passes::AmbiguityResolver::AmbiguityResolver(Utils::ErrorContainer& errors) noexcept
    : m_Types()
    , m_Current(nullptr)
    , m_ErrorContainer(errors)
{

}

void Bardlang::Parsing::Passes::AmbiguityResolver::apply(RawNode& rawAST)
{
    visit(rawAST);
}

void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::Raw::AmbiguousSymbolStatement& node)
{
    RawNode resolvedNode = m_Types.contains(node.statement[0].lexeme)
        ? node.resolveAsDeclaration(m_ErrorContainer)
        : node.resolveAsOperation(m_ErrorContainer);

    m_Current->swap(resolvedNode);
}
void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::Raw::Container& node)
{
    for (auto& childNode : node.nodes) {
        visit(childNode);
    }
}

void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::Raw::FunctionDefinition& node)
{
    visit(node.definition);
}

void Bardlang::Parsing::Passes::AmbiguityResolver::visit(RawNode& node)
{
    m_Current = &node;
    std::visit(*this, *node);
}
