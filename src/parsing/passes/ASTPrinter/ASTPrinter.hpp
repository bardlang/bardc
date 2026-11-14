/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ASTPrinter utility
*/

#pragma once

#include "../EmptyPass.hpp"
#include <Bardlang/parsing/nodes/variant.hpp>
#include <ostream>
#include <string>


namespace Bardlang::Parsing::Passes {
    class ASTPrinter : public EmptyPass<void> {
        unsigned short m_Depth;
        std::ostream& m_Stream;

        public:
            ASTPrinter(std::ostream& stream);

            using EmptyPass::operator();

            void operator()(const Nodes::BinaryOperation& node);
            void operator()(const Nodes::Container& node);
            void operator()(const Nodes::DynamicFunctionCall& node);
            void operator()(const Nodes::Float32Literal& node);
            void operator()(const Nodes::FloatCast& node);
            void operator()(const Nodes::FunctionDefinition& node);
            void operator()(const Nodes::Int32Literal& node);
            void operator()(const Nodes::IntCast& node);
            void operator()(const Nodes::PointerType& node);
            void operator()(const Nodes::Return& node);
            void operator()(const Nodes::StaticFunctionCall& node);
            void operator()(const Nodes::StringLiteral& node);
            void operator()(const Nodes::Type& node);
            void operator()(const Nodes::UintCast& node);
            void operator()(const Nodes::UnaryOperation& node);
            void operator()(const Nodes::VariableAccess& node);
            void operator()(const Nodes::VariableAssignment& node);
            void operator()(const Nodes::VariableDeclaration& node);

        private:
            inline std::ostream& stream() { return m_Stream << std::string(m_Depth * 2, ' '); }
    };
}
