/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguityResolver class
*/

#pragma once

#include "../EmptyRawPass.hpp"
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    class AmbiguityResolver : public EmptyRawPass<void> {
        using RawNode = std::unique_ptr<Nodes::Raw::Node>;

        RawNode* m_Current;
        Utils::ErrorContainer& m_ErrorContainer;

        const Utils::TypeMap& m_Types;
        Utils::TypeMap::ScopeID m_CurrentScope;

        public:
            AmbiguityResolver(const Utils::TypeMap& types, Utils::ErrorContainer& errors) noexcept;

            using EmptyRawPass::operator();

            void operator()(Nodes::Raw::AmbiguousSymbolStatement& node);
            void operator()(Nodes::Raw::FunctionDefinition& node);
            void operator()(Nodes::Raw::Container& node);

        private:
            void visit(RawNode& node);
    };
}
