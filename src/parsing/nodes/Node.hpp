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
    class AmbiguousSymbolStatementNode;
    class BinaryOperationNode;
    class ContainerNode;
    class FloatLiteralNode;
    class FunctionCallNode;
    class FunctionDefinitionNode;
    class IntegerLiteralNode;
    class PointerTypeNode;
    class StringLiteralNode;
    class TypeNode;
    class UnaryOperationNode;
    class VariableAccessNode;
    class VariableAssignmentNode;
    class VariableDeclarationNode;

    using Node = std::variant<AmbiguousSymbolStatementNode,
                              BinaryOperationNode,
                              ContainerNode,
                              FloatLiteralNode,
                              FunctionCallNode,
                              FunctionDefinitionNode,
                              IntegerLiteralNode,
                              PointerTypeNode,
                              StringLiteralNode,
                              TypeNode,
                              UnaryOperationNode,
                              VariableAccessNode,
                              VariableAssignmentNode,
                              VariableDeclarationNode>;

    using NodePtr = std::unique_ptr<Node>;

    template<typename T, typename... Args>
    inline NodePtr makeNodePtr(Args&&... args)
    {
        return std::make_unique<Node>(T(std::forward<Args>(args)...));
    }
}
