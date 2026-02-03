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
    class FloatLiteralNode;
    class IntegerLiteralNode;
    class StringLiteralNode;
    class VariableAssignmentNode;

    using Node = std::variant<ContainerNode,
                              FloatLiteralNode,
                              IntegerLiteralNode,
                              StringLiteralNode,
                              VariableAssignmentNode>;

    using NodePtr = std::unique_ptr<Node>;

    template<typename T, typename... Args>
    inline NodePtr makeNodePtr(Args&&... args)
    {
        return std::make_unique<Node>(T(std::forward<Args>(args)...));
    }
}
