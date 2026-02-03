/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ContainerNode
*/

#pragma once

#include "../Node.hpp"
#include <vector>


namespace Bardlang::Parsing::Nodes {
    class ContainerNode {
        std::vector<NodePtr> m_Nodes;

        public:
            ContainerNode();

            void pushNode(NodePtr&& node);

            std::vector<NodePtr>::iterator begin();
            std::vector<NodePtr>::iterator end();
    };
}
