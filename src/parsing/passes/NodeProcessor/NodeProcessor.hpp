/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** NodeProcessor class
*/

#pragma once

#include <Bardlang/parsing/nodes/variant.hpp>
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    class NodeProcessor {
        const Utils::TypeMap& m_Types;

        public:
            NodeProcessor(const Utils::TypeMap& types) noexcept;

            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::AmbiguousSymbolStatement& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::BinaryOperation& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Cast& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Container& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Float32Literal& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::FunctionCall& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::FunctionDefinition& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Int32Literal& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::PointerType& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Return& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::StringLiteral& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Type& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::UnaryOperation& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::VariableAccess& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::VariableAssignment& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::VariableDeclaration& node);

        private:
            std::unique_ptr<Nodes::Node> visit(std::unique_ptr<Nodes::Raw::Node>& node);
    };
}
