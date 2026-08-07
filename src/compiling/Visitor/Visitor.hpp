/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler Visitor class
*/

#pragma once

#include "../types/IType.hpp"
#include <Bardlang/parsing.hpp>
#include <IR/bytecode.hpp>


namespace Bardlang::Compiling {
    class Context;

    class Visitor : public Parsing::NodeVisitor<std::unique_ptr<IType>> {
        using Ret = std::unique_ptr<IType>;

        Context& m_Context;

        public:
            using Parsing::NodeVisitor<Ret>::operator();

            Visitor(Context& context);

            Ret operator()(const Parsing::Nodes::AmbiguousSymbolStatementNode& node);
            Ret operator()(const Parsing::Nodes::BinaryOperationNode& node);
            Ret operator()(const Parsing::Nodes::ContainerNode& node);
            Ret operator()(const Parsing::Nodes::FloatLiteralNode& node);
            Ret operator()(const Parsing::Nodes::FunctionCallNode& node);
            Ret operator()(const Parsing::Nodes::FunctionDefinitionNode& node);
            Ret operator()(const Parsing::Nodes::IntegerLiteralNode& node);
            Ret operator()(const Parsing::Nodes::PointerTypeNode& node);
            Ret operator()(const Parsing::Nodes::StringLiteralNode& node);
            Ret operator()(const Parsing::Nodes::TypeNode& node);
            Ret operator()(const Parsing::Nodes::UnaryOperationNode& node);
            Ret operator()(const Parsing::Nodes::VariableAccessNode& node);
            Ret operator()(const Parsing::Nodes::VariableAssignmentNode& node);
            Ret operator()(const Parsing::Nodes::VariableDeclarationNode& node);

        private:
            Ret visit(const Parsing::Nodes::NodePtr& node);
            Ret visit(const Parsing::Nodes::Node& node);

            void loadConstant(std::size_t address, const IType& value);
    };
}
