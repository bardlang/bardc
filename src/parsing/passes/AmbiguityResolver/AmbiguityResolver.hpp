/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguityResolver class
*/

#pragma once

#include "../../NodeVisitor.hpp"
#include <unordered_set>
#include <string_view>


namespace Bardlang::Parsing::Passes {
    class AmbiguityResolver : public BlankNodeVisitor<void> {
        std::unordered_set<std::string_view> m_Types;
        Nodes::NodePtr* m_Current;

        public:
            AmbiguityResolver() noexcept;

            inline void registerType(std::string_view name) { m_Types.insert(name); }
            void apply(Nodes::NodePtr& ast);

            using BlankNodeVisitor<void>::operator();
            void operator()(Nodes::AmbiguousSymbolStatementNode& node);
            void operator()(Nodes::FunctionDefinitionNode& node);
            void operator()(Nodes::ContainerNode& node);

        private:
            void visit(Nodes::NodePtr& node);
    };
}
