/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** PointerTypeNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class PointerTypeNode {
        NodePtr m_BaseType;

        public:
            PointerTypeNode(NodePtr&& base);

            inline const NodePtr& baseType() const noexcept { return m_BaseType; }
    };
}
