/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnaryOperation node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <memory>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct UnaryOperation {
        Lexing::Token op;
        std::unique_ptr<Processed::Node> value;
    };
}
