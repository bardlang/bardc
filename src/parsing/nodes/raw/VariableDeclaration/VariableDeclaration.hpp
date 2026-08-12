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


namespace Bardlang::Parsing::Nodes::Raw {
    struct VariableDeclaration {
        std::unique_ptr<Node> type;
        Lexing::Token identifier;
        std::unique_ptr<Node> initValue;  // may be nullptr

        inline bool hasInitValue() const noexcept { return static_cast<bool>(initValue); }
    };
}
