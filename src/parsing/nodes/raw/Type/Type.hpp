/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Type node
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes::Raw {
    struct TypeNode {
        Lexing::Token name;
    };
}
