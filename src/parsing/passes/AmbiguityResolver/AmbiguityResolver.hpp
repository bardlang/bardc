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
#include <unordered_set>
#include <string_view>


namespace Bardlang::Parsing::Passes {
    class AmbiguityResolver : public EmptyRawPass<void> {
        using RawNode = std::unique_ptr<Nodes::Raw::Node>;

        std::unordered_set<std::string_view> m_Types;
        RawNode* m_Current;
        Utils::ErrorContainer& m_ErrorContainer;

        public:
            AmbiguityResolver(Utils::ErrorContainer& errors) noexcept;

            inline void registerType(std::string_view name) { m_Types.insert(name); }
            void apply(RawNode& rawAST);

            using EmptyRawPass::operator();

            void operator()(Nodes::Raw::AmbiguousSymbolStatement& node);
            void operator()(Nodes::Raw::FunctionDefinition& node);
            void operator()(Nodes::Raw::Container& node);

        private:
            void visit(RawNode& node);
    };
}
