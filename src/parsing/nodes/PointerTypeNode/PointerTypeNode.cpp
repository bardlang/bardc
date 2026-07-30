/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** PointerTypeNode
*/

#include "PointerTypeNode.hpp"
#include <Bardlang/parsing.hpp>
#include <Bardlang/exceptions.hpp>
#include <cassert>


Bardlang::Parsing::Nodes::PointerTypeNode::PointerTypeNode(NodePtr&& base, const Lexing::Token& star)
    : m_BaseType(std::move(base))
    , m_Source()
{
    if (std::holds_alternative<TypeNode>(*m_BaseType)) {
        auto& type = std::get<TypeNode>(*m_BaseType);
        m_Source = type.name().source;
    } else if (std::holds_alternative<PointerTypeNode>(*m_BaseType)) {
        auto& type = std::get<PointerTypeNode>(*m_BaseType);
        m_Source = type.source();
    } else {
        throw Exceptions::CompilerException("illegal pointer type state (developer error)");
    }

    m_Source += star.source;
}

auto Bardlang::Parsing::Nodes::PointerTypeNode::source() const -> Utils::SourceInfo
{
    return m_Source;
}
