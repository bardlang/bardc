/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ASTPrinter utility
*/

#pragma once

#include "../../NodeVisitor.hpp"
#include <ostream>
#include <string>


namespace Bardlang::Parsing::Passes {
    class ASTPrinter : public Parsing::NodeVisitor<> {
        unsigned short m_Depth;
        std::ostream& m_Stream;

        public:
            using Parsing::NodeVisitor<>::operator();

            ASTPrinter(std::ostream& stream);

            void operator()(const Bardlang::Parsing::Nodes::AmbiguousSymbolStatementNode& node);
            void operator()(const Bardlang::Parsing::Nodes::BinaryOperationNode& node);
            void operator()(const Bardlang::Parsing::Nodes::ContainerNode& node);
            void operator()(const Bardlang::Parsing::Nodes::FloatLiteralNode& node);
            void operator()(const Bardlang::Parsing::Nodes::FunctionCallNode& node);
            void operator()(const Bardlang::Parsing::Nodes::FunctionDefinitionNode& node);
            void operator()(const Bardlang::Parsing::Nodes::IntegerLiteralNode& node);
            void operator()(const Bardlang::Parsing::Nodes::PointerTypeNode& node);
            void operator()(const Bardlang::Parsing::Nodes::StringLiteralNode& node);
            void operator()(const Bardlang::Parsing::Nodes::TypeNode& node);
            void operator()(const Bardlang::Parsing::Nodes::UnaryOperationNode& node);
            void operator()(const Bardlang::Parsing::Nodes::VariableAccessNode& node);
            void operator()(const Bardlang::Parsing::Nodes::VariableAssignmentNode& node);
            void operator()(const Bardlang::Parsing::Nodes::VariableDeclarationNode& node);

        private:
            inline std::ostream& stream() { return m_Stream << std::string(m_Depth * 2, ' '); }
    };
}
