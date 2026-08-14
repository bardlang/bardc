/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Return node
*/

#pragma once

#include "../Node.hpp"
#include <memory>


namespace Bardlang::Parsing::Nodes::Raw {
    struct Return {
        std::unique_ptr<Node> value;  // may be nullptr
    };
}
