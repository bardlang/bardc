/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** AmbiguousSymbolStatement node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <Bardlang/utils.hpp>
#include <vector>


namespace Bardlang::Parsing::Nodes::Raw {
    struct AmbiguousSymbolStatement {
        std::vector<Lexing::Token> statement;

        std::unique_ptr<RawNode> resolveAsFunctionDefinition();
        std::unique_ptr<RawNode> resolveAsDeclaration();
        std::unique_ptr<RawNode> resolveAsOperation();
    };
}
