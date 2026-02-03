/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** StringLiteralNode
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class StringLiteralNode {
        Lexing::Token m_Token;

        public:
            StringLiteralNode(Lexing::Token token);

            inline const std::string& value() const { return m_Token.lexeme; }
    };
}
