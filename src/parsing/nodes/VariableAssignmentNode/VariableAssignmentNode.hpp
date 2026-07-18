/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** VariableAssignmentNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class VariableAssignmentNode {
        Lexing::Token m_Identifier;
        NodePtr m_Value;

        public:
            VariableAssignmentNode(const Lexing::Token& identifier, NodePtr&& value);

            inline const Lexing::Token& getIdentifier() const { return m_Identifier; }
            inline NodePtr& getValue() { return m_Value; }
            inline const NodePtr& getValue() const { return m_Value; }
    };
}
