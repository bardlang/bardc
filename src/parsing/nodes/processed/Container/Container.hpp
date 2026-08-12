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


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct Container {
        std::vector<std::unique_ptr<Processed::Node>> nodes;
    };
}
