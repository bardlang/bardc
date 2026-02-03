/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FloatLiteralNode
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class FloatLiteralNode {
        Lexing::Token m_Token;
        double m_Value;

        public:
            FloatLiteralNode(const Lexing::Token& token);

            inline double value() const { return m_Value; }
    };
}
