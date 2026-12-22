/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TypeResolver pass
*/

#pragma once

#include "../EmptyRawPass.hpp"
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    /**
     * Parsing pass responsible for
     * determining what types exist and
     * in which scopes.
     */
    class TypeResolver : public EmptyRawPass<void> {
        Utils::TypeMap m_Types;
        Utils::TypeMap::ScopeID m_CurrentScope;

        public:
            TypeResolver(Utils::TypeMap&& types);

            inline Utils::TypeMap& types() noexcept { return m_Types; }

            using EmptyRawPass::operator();

            void operator()(Nodes::Raw::Container& node);
            void operator()(Nodes::Raw::FunctionDefinition& node);

        private:
            void visit(std::unique_ptr<Nodes::Raw::Node>& node);
            void visit(Nodes::Raw::Node& node);
    };
}
