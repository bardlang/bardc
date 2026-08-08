/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** AmbiguousSymbolStatement node
*/

#include "AmbiguousSymbolStatement.hpp"


auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsFunctionDefinition() -> std::unique_ptr<RawNode>
{
    return nullptr;
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsDeclaration() -> std::unique_ptr<RawNode>
{
    return nullptr;
}

auto Bardlang::Parsing::Nodes::Raw::AmbiguousSymbolStatement::resolveAsOperation() -> std::unique_ptr<RawNode>
{
    return nullptr;
}
