/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** EmptyPass class
*/

#pragma once

#include <Bardlang/parsing/nodes/variant.hpp>
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    template <typename T, Utils::DefaultValueProvider VP = Utils::DefaultValue<T>>
    class EmptyPass {
        public:
            using ReturnType = T;
            using ValueProvider = VP;

        public:
            constexpr EmptyPass() noexcept {}

            inline ReturnType operator()(const Nodes::BinaryOperation& node)     { return defaultValue(); }
            inline ReturnType operator()(const Nodes::Container& node)           { return defaultValue(); }
            inline ReturnType operator()(const Nodes::DynamicFunctionCall& node) { return defaultValue(); }
            inline ReturnType operator()(const Nodes::Float32Literal& node)      { return defaultValue(); }
            inline ReturnType operator()(const Nodes::FloatCast& node)           { return defaultValue(); }
            inline ReturnType operator()(const Nodes::FunctionDefinition& node)  { return defaultValue(); }
            inline ReturnType operator()(const Nodes::Int32Literal& node)        { return defaultValue(); }
            inline ReturnType operator()(const Nodes::IntCast& node)             { return defaultValue(); }
            inline ReturnType operator()(const Nodes::PointerType& node)         { return defaultValue(); }
            inline ReturnType operator()(const Nodes::Return& node)              { return defaultValue(); }
            inline ReturnType operator()(const Nodes::StaticFunctionCall& node)  { return defaultValue(); }
            inline ReturnType operator()(const Nodes::StringLiteral& node)       { return defaultValue(); }
            inline ReturnType operator()(const Nodes::Type& node)                { return defaultValue(); }
            inline ReturnType operator()(const Nodes::UintCast& node)            { return defaultValue(); }
            inline ReturnType operator()(const Nodes::UnaryOperation& node)      { return defaultValue(); }
            inline ReturnType operator()(const Nodes::VariableAccess& node)      { return defaultValue(); }
            inline ReturnType operator()(const Nodes::VariableAssignment& node)  { return defaultValue(); }
            inline ReturnType operator()(const Nodes::VariableDeclaration& node) { return defaultValue(); }

        private:
            static constexpr ReturnType defaultValue() { return ValueProvider::get(); }
    };
}
