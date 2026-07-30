/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** VariableDeclarationNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class VariableDeclarationNode {
        NodePtr m_Type;
        Lexing::Token m_Identifier;
        NodePtr m_InitValue;

        public:
            VariableDeclarationNode(NodePtr&& type, const Lexing::Token& identifier, NodePtr&& init = nullptr);

            inline const NodePtr& type() const { return m_Type; }

            inline const Lexing::Token& getIdentifier() const { return m_Identifier; }
            inline NodePtr& getInitValue() { return m_InitValue; }
            inline const NodePtr& getInitValue() const { return m_InitValue; }
    };
}
