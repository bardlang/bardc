/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Cast node
*/

#pragma once

#include "../Node.hpp"


namespace Bardlang::Parsing::Nodes::Raw {
    struct Cast {
        std::unique_ptr<Node> value;
        std::unique_ptr<Node> type;  // type to cast the value to
    };
}
