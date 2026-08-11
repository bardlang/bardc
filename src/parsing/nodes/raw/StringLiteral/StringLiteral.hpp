/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** StringLiteral node
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes::Raw {
    struct StringLiteralNode {
        Lexing::Token repr;

        inline const std::string& value() const { return repr.lexeme; }
    };
}
