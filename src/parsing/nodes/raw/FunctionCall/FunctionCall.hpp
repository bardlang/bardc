/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FunctionCall node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <vector>
#include <memory>


namespace Bardlang::Parsing::Nodes::Raw {
    struct FunctionCallNode {
        std::unique_ptr<Node> function;
        std::vector<std::unique_ptr<Node>> arguments;
    };
}
