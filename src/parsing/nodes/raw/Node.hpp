/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Raw Node type
*/

#pragma once

#include <variant>


namespace Bardlang::Parsing::Nodes::Raw {
    struct AmbiguousSymbolStatement;

    using Node = std::variant<AmbiguousSymbolStatement>;
}
