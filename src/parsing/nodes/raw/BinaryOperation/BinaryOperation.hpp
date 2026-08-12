/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BinaryOperation node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <memory>


namespace Bardlang::Parsing::Nodes::Raw {
    struct BinaryOperation {
        Lexing::Token op;
        std::unique_ptr<Node> lhs;
        std::unique_ptr<Node> rhs;
    };
}
