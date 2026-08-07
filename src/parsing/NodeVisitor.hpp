/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** NodeVisitor class
*/

#pragma once

#include "nodes/Node.hpp"
#include <Bardlang/exceptions.hpp>


namespace Bardlang::Parsing {
    template <typename T = void>
    class NodeVisitor {
        public:
            using ReturnType = T;

        public:
            constexpr NodeVisitor() noexcept {}

            inline ReturnType operator()(const Nodes::AmbiguousSymbolStatementNode& node) { throw Exceptions::Exception("unable to visit node of type AmbiguousSymbolStatementNode"); }
            inline ReturnType operator()(const Nodes::BinaryOperationNode& node)          { throw Exceptions::Exception("unable to visit node of type BinaryOperationNode"); }
            inline ReturnType operator()(const Nodes::ContainerNode& node)                { throw Exceptions::Exception("unable to visit node of type ContainerNode"); }
            inline ReturnType operator()(const Nodes::FloatLiteralNode& node)             { throw Exceptions::Exception("unable to visit node of type FloatLiteralNode"); }
            inline ReturnType operator()(const Nodes::FunctionCallNode& node)             { throw Exceptions::Exception("unable to visit node of type FunctionCallNode"); }
            inline ReturnType operator()(const Nodes::FunctionDefinitionNode& node)       { throw Exceptions::Exception("unable to visit node of type FunctionDefinitionNode"); }
            inline ReturnType operator()(const Nodes::IntegerLiteralNode& node)           { throw Exceptions::Exception("unable to visit node of type IntegerLiteralNode"); }
            inline ReturnType operator()(const Nodes::PointerTypeNode& node)              { throw Exceptions::Exception("unable to visit node of type PointerTypeNode"); }
            inline ReturnType operator()(const Nodes::StringLiteralNode& node)            { throw Exceptions::Exception("unable to visit node of type StringLiteralNode"); }
            inline ReturnType operator()(const Nodes::TypeNode& node)                     { throw Exceptions::Exception("unable to visit node of type TypeNode"); }
            inline ReturnType operator()(const Nodes::UnaryOperationNode& node)           { throw Exceptions::Exception("unable to visit node of type UnaryOperationNode"); }
            inline ReturnType operator()(const Nodes::VariableAccessNode& node)           { throw Exceptions::Exception("unable to visit node of type VariableAccessNode"); }
            inline ReturnType operator()(const Nodes::VariableAssignmentNode& node)       { throw Exceptions::Exception("unable to visit node of type VariableAssignmentNode"); }
            inline ReturnType operator()(const Nodes::VariableDeclarationNode& node)      { throw Exceptions::Exception("unable to visit node of type VariableDeclarationNode"); }
    };

    template <typename T = void>
    class BlankNodeVisitor {
        public:
            constexpr BlankNodeVisitor() noexcept {}

            inline T operator()(Nodes::AmbiguousSymbolStatementNode& node) {}
            inline T operator()(Nodes::BinaryOperationNode& node) {}
            inline T operator()(Nodes::ContainerNode& node) {}
            inline T operator()(Nodes::FloatLiteralNode& node) {}
            inline T operator()(Nodes::FunctionCallNode& node) {}
            inline T operator()(Nodes::FunctionDefinitionNode& node) {}
            inline T operator()(Nodes::IntegerLiteralNode& node) {}
            inline T operator()(Nodes::PointerTypeNode& node) {}
            inline T operator()(Nodes::StringLiteralNode& node) {}
            inline T operator()(Nodes::TypeNode& node) {}
            inline T operator()(Nodes::UnaryOperationNode& node) {}
            inline T operator()(Nodes::VariableAccessNode& node) {}
            inline T operator()(Nodes::VariableAssignmentNode& node) {}
            inline T operator()(Nodes::VariableDeclarationNode& node) {}
    };
}
