/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** StaticFunctionCall node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <vector>
#include <memory>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct StaticFunctionCall {
        Lexing::Token function;
        std::vector<std::unique_ptr<Node>> arguments;
    };
}
