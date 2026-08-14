/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** InformationRetriever class
*/

#include "InformationRetriever.hpp"
#include <Bardlang/parsing/nodes.hpp>


Bardlang::Parsing::Passes::InformationRetriever::InformationRetriever() noexcept
    : m_Info()
{

}

auto Bardlang::Parsing::Passes::InformationRetriever::apply(std::unique_ptr<Nodes::Raw::Node>& node) && -> ASTInformation
{
    visit(node);
    return m_Info;
}

void Bardlang::Parsing::Passes::InformationRetriever::operator()(Nodes::Raw::Container& container)
{
    for (auto& node : container.nodes) {
        visit(node);
    }
}

void Bardlang::Parsing::Passes::InformationRetriever::operator()(Nodes::Raw::FunctionDefinition& node)
{
    m_Info.functions.insert(node.name.lexeme);
    visit(node.definition);  // in case there are nested functions
}

void Bardlang::Parsing::Passes::InformationRetriever::visit(std::unique_ptr<Nodes::Raw::Node>& node)
{
    if (!node)
        return;

    std::visit(*this, *node);
}
