/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** NodeProcessor class
*/

#pragma once

#include "../EmptyRawPass.hpp"
#include <Bardlang/parsing/nodes/variant.hpp>
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    namespace Impl {
        struct NodeProcessorError : Exceptions::Exception {
            NodeProcessorError()
                : Exception("node processor: visiting unsupported node type")
            {}
        };

        using NodeProcessorDefault = Utils::ThrowDefaultValue<std::unique_ptr<Nodes::Node>, NodeProcessorError>;
    }

    class NodeProcessor : public EmptyRawPass<std::unique_ptr<Nodes::Node>, Impl::NodeProcessorDefault> {
        const Utils::TypeMap& m_Types;
        const Utils::TypeMap& m_Functions;
        Utils::TypeMap::ScopeID m_CurrentScope;

        public:
            NodeProcessor(const Utils::TypeMap& types, const Utils::TypeMap& functions) noexcept;

            using EmptyRawPass::operator();

            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::BinaryOperation& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Cast& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Container& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Float32Literal& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::FunctionCall& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::FunctionDefinition& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Int32Literal& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::Return& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::StringLiteral& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::UnaryOperation& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::VariableAccess& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::VariableAssignment& node);
            std::unique_ptr<Nodes::Node> operator()(Nodes::Raw::VariableDeclaration& node);

        private:
            std::unique_ptr<Nodes::Node> visit(std::unique_ptr<Nodes::Raw::Node>& node);
    };
}
