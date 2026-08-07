/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguousSymbolStatementNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <Bardlang/utils.hpp>
#include <vector>


namespace Bardlang::Parsing {
    class Parser;
}

namespace Bardlang::Parsing::Nodes {
    class AmbiguousSymbolStatementNode {
        Utils::ErrorContainer& m_ErrorContainer;
        std::vector<Lexing::Token> m_Statement;

        public:
            AmbiguousSymbolStatementNode(Utils::ErrorContainer& errors);

            inline void pushToken(const Lexing::Token& token) { m_Statement.push_back(token); }
            inline const Lexing::Token& ambiguousToken() const noexcept { return m_Statement[0]; }

            NodePtr resolveAsDeclaration() const;
            NodePtr resolveAsOperation() const;
    };
}
