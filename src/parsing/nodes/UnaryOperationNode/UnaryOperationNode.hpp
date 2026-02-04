/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnaryOperationNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class UnaryOperationNode {
        Lexing::Token m_Operator;
        Nodes::NodePtr m_Value;

        public:
            UnaryOperationNode(const Lexing::Token& op, Nodes::NodePtr&& value);

            Nodes::Node& value();
            const Nodes::Node& value() const;

            const Lexing::Token& op() const { return m_Operator; }
    };
}
