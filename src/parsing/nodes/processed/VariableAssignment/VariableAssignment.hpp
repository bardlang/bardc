/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** VariableAssignment node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>
#include <memory>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct VariableAssignment {
        Lexing::Token identifier;
        std::unique_ptr<Processed::Node> value;
    };
}
