/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** EmptyPass class
*/

#pragma once

#include <Bardlang/parsing/nodes/variant.hpp>


namespace Bardlang::Parsing::Passes {
    template <typename T>
    class EmptyPass {
        public:
            using ReturnType = T;

        public:
            constexpr EmptyPass() noexcept {}

            inline ReturnType operator()(Nodes::Raw::AmbiguousSymbolStatement& node) {}
            inline ReturnType operator()(Nodes::Raw::BinaryOperation& node) {}
            inline ReturnType operator()(Nodes::Raw::Container& node) {}
            inline ReturnType operator()(Nodes::Raw::Float32Literal& node) {}
            inline ReturnType operator()(Nodes::Raw::FunctionCall& node) {}
            inline ReturnType operator()(Nodes::Raw::FunctionDefinition& node) {}
            inline ReturnType operator()(Nodes::Raw::Int32Literal& node) {}
            inline ReturnType operator()(Nodes::Raw::PointerType& node) {}
            inline ReturnType operator()(Nodes::Raw::Return& node) {}
            inline ReturnType operator()(Nodes::Raw::StringLiteral& node) {}
            inline ReturnType operator()(Nodes::Raw::Type& node) {}
            inline ReturnType operator()(Nodes::Raw::UnaryOperation& node) {}
            inline ReturnType operator()(Nodes::Raw::VariableAccess& node) {}
            inline ReturnType operator()(Nodes::Raw::VariableAssignment& node) {}
            inline ReturnType operator()(Nodes::Raw::VariableDeclaration& node) {}
        };
}
