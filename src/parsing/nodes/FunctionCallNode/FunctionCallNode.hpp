/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FunctionCallNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <vector>


namespace Bardlang::Parsing::Nodes {
    class FunctionCallNode {
        Nodes::NodePtr m_Function;
        std::vector<Nodes::NodePtr> m_Arguments;

        public:
            FunctionCallNode(Nodes::NodePtr&& fnc, std::vector<Nodes::NodePtr>&& args);

            const Nodes::Node& getFnc() const;
            const std::vector<Nodes::NodePtr>& getArgs() const;
    };
}
