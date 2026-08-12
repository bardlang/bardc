/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Float32Literal node
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes::Raw {
    struct Float32Literal {
        Lexing::Token repr;

        float value() const;
    };
}
