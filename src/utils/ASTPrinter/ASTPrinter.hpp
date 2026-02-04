/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ASTPrinter utility
*/

#pragma once

#include <Bardlang/parsing.hpp>
#include <ostream>
#include <string>


namespace Bardlang::Utils {
    class ASTPrinter : public Parsing::Nodes::INodeVisitor<void> {
        unsigned short m_Depth;
        std::ostream& m_Stream;

        public:
            ASTPrinter(std::ostream& stream);

            void operator()(const Bardlang::Parsing::Nodes::BinaryOperationNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::ContainerNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::FloatLiteralNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::FunctionCallNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::FunctionDefinitionNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::IntegerLiteralNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::StringLiteralNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::UnaryOperationNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::VariableAccessNode& node) override;
            void operator()(const Bardlang::Parsing::Nodes::VariableAssignmentNode& node) override;

        private:
            inline std::ostream& stream() { return m_Stream << std::string(m_Depth * 2, ' '); }
    };
}
