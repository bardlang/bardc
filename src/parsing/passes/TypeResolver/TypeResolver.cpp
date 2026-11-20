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
}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::BinaryOperation& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Cast& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Container& node)
{
    for (auto& childNode : node.nodes) {
        visit(childNode);
    }
}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Float32Literal& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::FunctionCall& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::FunctionDefinition& node)
{
    auto oldScope = m_CurrentScope;

    node.scope = m_Types.emplace(m_CurrentScope);
    m_CurrentScope = node.scope;

    visit(node.definition);

    m_CurrentScope = oldScope;
}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Int32Literal& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::PointerType& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Return& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::StringLiteral& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::Type& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::UnaryOperation& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::VariableAccess& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::VariableAssignment& node)
{

}

void Bardlang::Parsing::Passes::TypeResolver::operator()(Nodes::Raw::VariableDeclaration& node)
{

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
