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


namespace Bardlang::Parsing::Nodes {
    class AmbiguousSymbolStatementNode {
        Lexing::Token m_Type;
        Lexing::Token m_Operator;
        Lexing::Token m_Identifier;

        public:
            AmbiguousSymbolStatementNode(const Lexing::Token& type, const Lexing::Token& op, const Lexing::Token& identifier);

            inline const Lexing::Token& typeIdentifier() const noexcept { return m_Type; }

            VariableDeclarationNode resolveAsDeclaration() const;
            BinaryOperationNode resolveAsOperation() const;
    };
}
