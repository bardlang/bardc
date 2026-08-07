/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguousSymbolStatementNode
*/

#pragma once

#include "../VariableDeclarationNode/VariableDeclarationNode.hpp"
#include "../BinaryOperationNode/BinaryOperationNode.hpp"
#include <Bardlang/lexing.hpp>
#include <vector>


namespace Bardlang::Parsing::Nodes {
    class AmbiguousSymbolStatementNode {
        std::vector<Lexing::Token> m_Statement;

        public:
            AmbiguousSymbolStatementNode();

            inline void pushToken(const Lexing::Token& token) { m_Statement.push_back(token); }
            inline const Lexing::Token& ambiguousToken() const noexcept { return m_Statement[0]; }

            VariableDeclarationNode resolveAsDeclaration() const;
            BinaryOperationNode resolveAsOperation() const;
    };
}
