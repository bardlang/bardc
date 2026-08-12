/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Container node
*/

#pragma once

#include "../Node.hpp"
#include <vector>
#include <memory>


namespace Bardlang::Parsing::Nodes::Raw {
    struct Container {
        std::vector<std::unique_ptr<Node>> nodes;
    };
}
