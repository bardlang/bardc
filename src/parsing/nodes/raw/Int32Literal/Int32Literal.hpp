/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Int32Literal node
*/

#pragma once

#include <Bardlang/lexing.hpp>
#include <cstdint>


namespace Bardlang::Parsing::Nodes::Raw {
    struct Int32Literal {
        Lexing::Token repr;

        std::int32_t value() const;
    };
}
