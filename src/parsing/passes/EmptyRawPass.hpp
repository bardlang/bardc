/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** EmptyRawPass class
*/

#pragma once

#include <Bardlang/parsing/nodes/variant.hpp>
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    template <typename T, Utils::DefaultValueProvider VP = Utils::DefaultValue<T>>
    class EmptyRawPass {
        public:
            using ReturnType = T;
            using ValueProvider = VP;

        public:
            constexpr EmptyRawPass() noexcept {}

            inline ReturnType operator()(Nodes::Raw::AmbiguousSymbolStatement& node) { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::BinaryOperation& node)          { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::Cast& node)                     { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::Container& node)                { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::Float32Literal& node)           { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::FunctionCall& node)             { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::FunctionDefinition& node)       { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::Int32Literal& node)             { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::PointerType& node)              { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::Return& node)                   { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::StringLiteral& node)            { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::Type& node)                     { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::UnaryOperation& node)           { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::VariableAccess& node)           { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::VariableAssignment& node)       { return defaultValue(); }
            inline ReturnType operator()(Nodes::Raw::VariableDeclaration& node)      { return defaultValue(); }

        private:
            static constexpr ReturnType defaultValue() { return ValueProvider::get(); }
    };
}
