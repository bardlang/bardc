/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TypeMap class
*/

#include "TypeMap.hpp"
#include <Bardlang/exceptions.hpp>
#include <Bardlang/types.hpp>
#include <cassert>


Bardlang::Utils::TypeMap::TypeMap()
    : m_Types()
    , m_Scopes()
{
    m_Scopes.emplace_back();
}

/**
 * Registers a new type into
 * the current scope.
 *
 * The type pointer will be
 * valid even if the stack
 * has ended.
 */
void Bardlang::Utils::TypeMap::registerType(const std::string& name, std::unique_ptr<Types::IType>&& type)
{
    assert(!m_Types.empty());

    auto& savedType = m_Types.emplace_back(std::move(type));
    m_Scopes.back().types.emplace(name, savedType.get());
}

/**
 * Determines if the specified
 * type is contained in the local
 * type map (i.e. without checking
 * in the parent map).
 */
bool Bardlang::Utils::TypeMap::containsLocal(const std::string& name) const
{
    assert(!m_Scopes.empty());

    auto it = m_Scopes.back().types.find(name);
    return it != m_Scopes.back().types.cend();
}

/**
 * Determines if the specified
 * type is contained in the type
 * map. If the type isn't part
 * of the current scope, the parent
 * scope is checked.
 */
bool Bardlang::Utils::TypeMap::contains(const std::string& name) const
{
    assert(!m_Types.empty());

    for (auto it = m_Scopes.rbegin(); it != m_Scopes.rend(); ++it) {
        if (!it->types.contains(name))
            continue;
        return true;
    }

    return false;
}

/**
 * Retrieves a type from the map.
 * If the specified name doesn't
 * match a type, nullptr is returned
 * instead.
 */
auto Bardlang::Utils::TypeMap::operator[](const std::string& name) const -> const Types::IType*
{
    assert(!m_Types.empty());

    for (auto scope = m_Scopes.crbegin(); scope != m_Scopes.crend(); ++scope) {
        auto it = scope->types.find(name);
        if (it == scope->types.cend())
            continue;
        return it->second;
    }

    return nullptr;
}

/**
 * Loads the default types into the
 * current scope.
 */
void Bardlang::Utils::TypeMap::loadDefaultTypes()
{
    registerType("void", std::make_unique<Types::Void>());

    registerType("bool", std::make_unique<Types::Bool>());
    registerType("char", std::make_unique<Types::Char>());

    registerType("int8", std::make_unique<Types::Int8>());
    registerType("int32", std::make_unique<Types::Int32>());

    registerType("uint8", std::make_unique<Types::Uint8>());
    registerType("uint32", std::make_unique<Types::Uint32>());

    registerType("float32", std::make_unique<Types::Float32>());
}
