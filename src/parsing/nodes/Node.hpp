/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Parser Nodes
*/

#pragma once

#include <variant>
#include <memory>


namespace Bardlang::Parsing::Nodes {
    class ContainerNode;
    class StringLiteralNode;

    using Node = std::variant<ContainerNode,
                              StringLiteralNode>;

    using NodePtr = std::unique_ptr<Node>;
}
