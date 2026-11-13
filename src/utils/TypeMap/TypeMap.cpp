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
    : m_Container()
    , m_Parent(nullptr)
{

}

/**
 * Creates a sub-typemap.
 */
auto Bardlang::Utils::TypeMap::submap() -> TypeMap
{
    TypeMap map;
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

/**
 * Retrieves a type from the map.
 * Throws an error if the specified
 * type doesn't exist.
 */
auto Bardlang::Utils::TypeMap::operator[](const std::string& name) -> std::shared_ptr<Types::IType>
{
    auto it = m_Container.find(name);
    if (it != m_Container.cend())
        return it->second;

    if (!m_Parent)
        throw std::out_of_range("unknown type");

    return (*m_Parent)[name];
}

/**
 * Loads the default types into
 * the current map.
 */
void Bardlang::Utils::TypeMap::loadDefaultTypes()
{
    m_Container.emplace("void", std::make_unique<Types::Void>());

    m_Container.emplace("bool", std::make_unique<Types::Bool>());
    m_Container.emplace("char", std::make_unique<Types::Char>());

    m_Container.emplace("int8", std::make_unique<Types::Int8>());
    m_Container.emplace("int32", std::make_unique<Types::Int32>());

    m_Container.emplace("uint8", std::make_unique<Types::Uint8>());
    m_Container.emplace("uint32", std::make_unique<Types::Uint32>());

    m_Container.emplace("float32", std::make_unique<Types::Float32>());
}
