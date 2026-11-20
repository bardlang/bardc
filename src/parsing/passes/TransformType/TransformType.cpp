/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TransformType pass
*/

#include "TransformType.hpp"
#include <Bardlang/parsing/nodes.hpp>


Bardlang::Parsing::Passes::TransformType::TransformType(const Utils::TypeMap& types, Utils::TypeMap::ScopeID scope)
    : m_Types(types)
    , m_Scope(scope)
{

}

auto Bardlang::Parsing::Passes::TransformType::operator()(Nodes::Raw::Type& node) -> std::unique_ptr<Types::IType>
{
    const auto& type = m_Types.get(m_Scope, node.name);
    return type.clone();
}

auto Bardlang::Parsing::Passes::TransformType::operator()(Nodes::Raw::PointerType& node) -> std::unique_ptr<Types::IType>
{
    auto baseType = std::visit(*this, *node.baseType);
    return std::make_unique<Types::Pointer>(std::move(baseType));
}
