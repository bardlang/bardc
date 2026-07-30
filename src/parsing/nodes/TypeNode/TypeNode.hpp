/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TypeNode
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class TypeNode {
        Lexing::Token m_Name;

        public:
            TypeNode(const Lexing::Token& name);

            inline const Lexing::Token& name() const noexcept { return m_Name; }
    };
}
