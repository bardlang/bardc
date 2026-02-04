/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** VariableAccessNode
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class VariableAccessNode {
        Lexing::Token m_Identifier;

        public:
            VariableAccessNode(const Lexing::Token& identifier);

            inline const Lexing::Token& getIdentifier() const { return m_Identifier; };
    };
}
