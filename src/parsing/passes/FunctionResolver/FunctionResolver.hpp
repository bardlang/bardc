/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FunctionResolver pass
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
    class FunctionResolver : public EmptyRawPass<void> {
        Utils::TypeMap m_Functions;
        const Utils::TypeMap& m_Types;
        Utils::TypeMap::ScopeID m_CurrentScope;

        public:
            FunctionResolver(Utils::TypeMap&& functions, const Utils::TypeMap& types);

            inline Utils::TypeMap& functions() noexcept { return m_Functions; }

            using EmptyRawPass::operator();

            void operator()(Nodes::Raw::Container& node);
            void operator()(Nodes::Raw::FunctionDefinition& node);

        private:
            void visit(std::unique_ptr<Nodes::Raw::Node>& node);
            void visit(Nodes::Raw::Node& node);

            std::unique_ptr<Types::IType> getType(std::unique_ptr<Nodes::Raw::Node>& node) const;
    };
}
