/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BinaryOperationNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class BinaryOperationNode {
        Lexing::Token m_Operator;
        Nodes::NodePtr m_LHS;
        Nodes::NodePtr m_RHS;

        public:
            BinaryOperationNode(const Lexing::Token& op, Nodes::NodePtr&& lhs, Nodes::NodePtr&& rhs);

            inline Nodes::NodePtr& left() { return m_LHS; }
            inline const Nodes::NodePtr& left() const { return m_LHS; }

            inline Nodes::NodePtr& right() { return m_RHS; }
            inline const Nodes::NodePtr& right() const { return m_RHS; }

            const Lexing::Token& op() const { return m_Operator; }
    };
}
