/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler Visitor class
*/

#pragma once

#include "../../parsing/nodes/Node.hpp"
#include "../BardlangType.hpp"
#include <IR/bytecode.hpp>


namespace Bardlang::Compiling {
    class Context;

    class Visitor {
        using Ret = BardlangType;

        Context& m_Context;

        public:
            Visitor(Context& context);

            Ret operator()(const Parsing::Nodes::BinaryOperationNode& node);
            Ret operator()(const Parsing::Nodes::ContainerNode& node);
            Ret operator()(const Parsing::Nodes::FloatLiteralNode& node);
            Ret operator()(const Parsing::Nodes::FunctionCallNode& node);
            Ret operator()(const Parsing::Nodes::FunctionDefinitionNode& node);
            Ret operator()(const Parsing::Nodes::IntegerLiteralNode& node);
            Ret operator()(const Parsing::Nodes::StringLiteralNode& node);
            Ret operator()(const Parsing::Nodes::UnaryOperationNode& node);
            Ret operator()(const Parsing::Nodes::VariableAccessNode& node);
            Ret operator()(const Parsing::Nodes::VariableAssignmentNode& node);

        private:
            Ret visit(const Parsing::Nodes::NodePtr& node);
            Ret visit(const Parsing::Nodes::Node& node);

            IR::OpCode opCodeAdd(BardlangTypeIndex type);
            IR::OpCode opCodeSub(BardlangTypeIndex type);
            IR::OpCode opCodeMul(BardlangTypeIndex type);
            IR::OpCode opCodeDiv(BardlangTypeIndex type);
            IR::OpCode opCodeMod(BardlangTypeIndex type);
    };
}
