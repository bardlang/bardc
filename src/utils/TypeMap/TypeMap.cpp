/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TypeMap class
*/

#include "TypeMap.hpp"
#include <Bardlang/exceptions.hpp>


Bardlang::Utils::TypeMap::TypeMap(bool loadDefaults)
    : m_Container()
    , m_Parent(nullptr)
{
    if (loadDefaults)
        loadDefaultTypes();
}

/**
 * Creates a new sub-typemap.
 */
auto Bardlang::Utils::TypeMap::submap() -> TypeMap
{
    TypeMap map(false);
    map.m_Parent = this;
    return map;
}

/**
 * Determines if the specified
 * type is contained in the local
 * type map (i.e. without checking
 * in the parent map).
 */
bool Bardlang::Utils::TypeMap::containsLocal(const std::string& name) const
{
    auto it = m_Container.find(name);
    return it != m_Container.cend();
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
    if (containsLocal(name))
        return true;

    return m_Parent
        ? m_Parent->contains(name)
        : false;
}

auto Bardlang::Utils::TypeMap::operator[](const std::string& name) -> std::unique_ptr<Types::IType>&
{
    auto it = m_Container.find(name);
    if (it != m_Container.end())
        return it->second;

    if (!m_Parent)
        throw std::out_of_range("unknown type");

    return (*m_Parent)[name];
}

auto Bardlang::Utils::TypeMap::operator[](const std::string& name) const -> const std::unique_ptr<Types::IType>&
{
    auto it = m_Container.find(name);
    if (it != m_Container.end())
        return it->second;

    if (!m_Parent)
        throw std::out_of_range("unknown type");

    return (*m_Parent)[name];
}
