/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FloatCast node
*/

#pragma once

#include "../Node.hpp"


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct FloatCast {
        std::unique_ptr<Node> value;
        std::size_t size;  // byte size of the resulting float type
    };
}
