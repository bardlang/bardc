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
    class VariableRef;

    class Visitor {
        using Ret = std::unique_ptr<IType>;

        Context& m_Context;

        public:
            Visitor(Context& context);

            Ret operator()(const Parsing::Nodes::BinaryOperation& node);
            Ret operator()(const Parsing::Nodes::Container& node);
            Ret operator()(const Parsing::Nodes::DynamicFunctionCall& node);
            Ret operator()(const Parsing::Nodes::Float32Literal& node);
            Ret operator()(const Parsing::Nodes::FloatCast& node);
            Ret operator()(const Parsing::Nodes::FunctionDefinition& node);
            Ret operator()(const Parsing::Nodes::Int32Literal& node);
            Ret operator()(const Parsing::Nodes::IntCast& node);
            // Ret operator()(const Parsing::Nodes::PointerType& node);
            Ret operator()(const Parsing::Nodes::Return& node);
            Ret operator()(const Parsing::Nodes::StaticFunctionCall& node);
            Ret operator()(const Parsing::Nodes::StringLiteral& node);
            // Ret operator()(const Parsing::Nodes::Type& node);
            Ret operator()(const Parsing::Nodes::UintCast& node);
            Ret operator()(const Parsing::Nodes::UnaryOperation& node);
            Ret operator()(const Parsing::Nodes::VariableAccess& node);
            Ret operator()(const Parsing::Nodes::VariableAssignment& node);
            Ret operator()(const Parsing::Nodes::VariableDeclaration& node);

        private:
            Ret visit(const std::unique_ptr<Parsing::Nodes::Node>& node);
            Ret visit(const Parsing::Nodes::Node& node);

            void loadConstant(std::size_t address, const IType& value);
            void storeVariable(const VariableRef& ref);
    };
}
