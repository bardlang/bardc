/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** InformationRetriever class
*/

#pragma once

#include "../EmptyPass.hpp"
#include <unordered_set>
#include <string_view>


namespace Bardlang::Parsing::Passes {
    struct ASTInformation {
        std::unordered_set<std::string_view> types;
        std::unordered_set<std::string_view> functions;
    };
    
    /**
     * Information retriever pass.
     *
     * This pass is responsible for
     * retrieving all typenames, as
     * well as retrieving all function
     * names from the AST, without
     * modifying it in any way.
     *
     * The resulting ASTInformation struct
     * is only valid as long as the AST
     * itself is, as it doesn't own any
     * information.
     */
    class InformationRetriever : public EmptyPass<void> {
        ASTInformation m_Info;

        public:
            InformationRetriever() noexcept;

            ASTInformation apply(std::unique_ptr<Nodes::Raw::Node>& node) &&;

            using EmptyPass<void>::operator();

            void operator()(Nodes::Raw::Container& node);
            void operator()(Nodes::Raw::FunctionDefinition& node);

        private:
            void visit(std::unique_ptr<Nodes::Raw::Node>& node);
    };
}
