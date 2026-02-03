/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IntegerLiteralNode
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class IntegerLiteralNode {
        Lexing::Token m_Token;
        long long m_Value;

        public:
            IntegerLiteralNode(const Lexing::Token& token);

            inline long long value() const { return m_Value; }
    };
}
