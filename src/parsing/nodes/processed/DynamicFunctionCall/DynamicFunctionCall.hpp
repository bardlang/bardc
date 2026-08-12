/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** DynamicFunctionCall node
*/

#pragma once

#include "../Node.hpp"
#include <vector>
#include <memory>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct DynamicFunctionCall {
        std::unique_ptr<Node> function;
        std::vector<std::unique_ptr<Node>> arguments;
    };
}
