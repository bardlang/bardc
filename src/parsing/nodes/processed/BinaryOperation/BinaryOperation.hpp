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


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct BinaryOperation {
        Lexing::Token op;
        std::unique_ptr<Processed::Node> lhs;
        std::unique_ptr<Processed::Node> rhs;
    };
}
