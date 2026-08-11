/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** VariableAccess node
*/

#pragma once

#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes::Raw {
    struct VariableAccess {
        Lexing::Token identifier;
    };
}
