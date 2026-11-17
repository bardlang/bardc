/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TypeMap utility class
*/

#include "TypeMap.hpp"
#include <Bardlang/lexing.hpp>
#include <Bardlang/types.hpp>
#include <memory>


Bardlang::Utils::TypeMap::TypeMap() noexcept
    : ScopeMap()
{

}

auto Bardlang::Utils::TypeMap::get(ScopeID scope, const std::string& name) const -> const Types::IType&
{
    auto it = find(scope, name);
    if (it != global().end())
        return *it->second;

    throw std::out_of_range("unknown type \"" + name + "\"");
}

auto Bardlang::Utils::TypeMap::get(ScopeID scope, const Lexing::Token& name) const -> const Types::IType&
{
    auto it = find(scope, name.lexeme);
    if (it != global().end())
        return *it->second;

    throw Exceptions::UnknownTypeException(name);
}

bool Bardlang::Utils::TypeMap::contains(ScopeID scope, const std::string& name) const noexcept
{
    return find(scope, name) != global().end();
}

bool Bardlang::Utils::TypeMap::contains(ScopeID scope, const Lexing::Token& name) const noexcept
{
    return contains(scope, name.lexeme);
}

auto Bardlang::Utils::TypeMap::find(ScopeID scope, const std::string& name) const noexcept -> std::unordered_map<std::string, std::unique_ptr<Types::IType>>::const_iterator
{
    while (scope != 0) {
        const auto& currentScope = at(scope);
        auto it = currentScope.find(name);
        if (it != currentScope.end())
            return it;
        scope = parent(scope);
    }

    return global().end();
}
