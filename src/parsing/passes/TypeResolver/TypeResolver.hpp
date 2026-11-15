/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TypeResolver pass
*/

#pragma once

#include "../EmptyRawPass.hpp"
#include <Bardlang/types.hpp>
#include <unordered_map>


namespace Bardlang::Parsing::Passes {
    /**
     * Parsing pass responsible for
     * determining what types exist and
     * in which scopes.
     */
    class TypeResolver : public EmptyRawPass<void> {
        using TypeMap = Utils::ScopeMap<std::unordered_map<std::string, std::unique_ptr<Types::IType>>>;

        TypeMap m_Types;
        TypeMap::ScopeID m_CurrentScope;

        public:
            TypeResolver();

            inline TypeMap& types() noexcept { return m_Types; }

            using EmptyRawPass::operator();

            void operator()(Nodes::Raw::BinaryOperation& node);
            void operator()(Nodes::Raw::Cast& node);
            void operator()(Nodes::Raw::Container& node);
            void operator()(Nodes::Raw::Float32Literal& node);
            void operator()(Nodes::Raw::FunctionCall& node);
            void operator()(Nodes::Raw::FunctionDefinition& node);
            void operator()(Nodes::Raw::Int32Literal& node);
            void operator()(Nodes::Raw::PointerType& node);
            void operator()(Nodes::Raw::Return& node);
            void operator()(Nodes::Raw::StringLiteral& node);
            void operator()(Nodes::Raw::Type& node);
            void operator()(Nodes::Raw::UnaryOperation& node);
            void operator()(Nodes::Raw::VariableAccess& node);
            void operator()(Nodes::Raw::VariableAssignment& node);
            void operator()(Nodes::Raw::VariableDeclaration& node);

        private:
            void visit(std::unique_ptr<Nodes::Raw::Node>& node);
            void visit(Nodes::Raw::Node& node);
    };
}
