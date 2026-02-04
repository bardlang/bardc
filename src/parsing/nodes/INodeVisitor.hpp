/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** INodeVisitor interface
*/

#pragma once

#include "Node.hpp"


namespace Bardlang::Parsing::Nodes {
    template <typename T>
    class INodeVisitor {
        using Ret = T;

        public:
            virtual ~INodeVisitor() = default;

            virtual Ret operator()(const BinaryOperationNode& node) = 0;
            virtual Ret operator()(const ContainerNode& node) = 0;
            virtual Ret operator()(const FloatLiteralNode& node) = 0;
            virtual Ret operator()(const FunctionCallNode& node) = 0;
            virtual Ret operator()(const FunctionDefinitionNode& node) = 0;
            virtual Ret operator()(const IntegerLiteralNode& node) = 0;
            virtual Ret operator()(const StringLiteralNode& node) = 0;
            virtual Ret operator()(const UnaryOperationNode& node) = 0;
            virtual Ret operator()(const VariableAccessNode& node) = 0;
            virtual Ret operator()(const VariableAssignmentNode& node) = 0;
    };
}
