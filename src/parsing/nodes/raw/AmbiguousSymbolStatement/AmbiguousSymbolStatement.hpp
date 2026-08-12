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

        bool mayBeFunction() const;

        std::unique_ptr<Node> resolveAsFunctionDefinition(Utils::ErrorContainer& errors);
        std::unique_ptr<Node> resolveAsDeclaration(Utils::ErrorContainer& errors);
        std::unique_ptr<Node> resolveAsOperation(Utils::ErrorContainer& errors);
    };
}
