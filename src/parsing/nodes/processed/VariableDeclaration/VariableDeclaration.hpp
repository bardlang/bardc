/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** VariableDeclaration node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <memory>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct VariableDeclaration {
        std::unique_ptr<Processed::Node> type;
        Lexing::Token identifier;
        std::unique_ptr<Processed::Node> initValue;  // may be nullptr
    };
}
