/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguityResolver class
*/

#include "AmbiguityResolver.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Passes::AmbiguityResolver::AmbiguityResolver() noexcept
    : m_Types()
    , m_Current(nullptr)
{

}

void Bardlang::Parsing::Passes::AmbiguityResolver::apply(Nodes::NodePtr& ast)
{
    visit(ast);
}

void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::AmbiguousSymbolStatementNode& node)
{
    Nodes::NodePtr resolvedNode = m_Types.contains(node.ambiguousToken().lexeme)
        ? node.resolveAsDeclaration()
        : node.resolveAsOperation();

    m_Current->swap(resolvedNode);
}
void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::ContainerNode& node)
{
    for (auto& childNode : node) {
        visit(childNode);
    }
}

void Bardlang::Parsing::Passes::AmbiguityResolver::operator()(Nodes::FunctionDefinitionNode& node)
{
    visit(node.getDefinition());
}

void Bardlang::Parsing::Passes::AmbiguityResolver::visit(Nodes::NodePtr& node)
{
    m_Current = &node;
    std::visit(*this, *node);
}
