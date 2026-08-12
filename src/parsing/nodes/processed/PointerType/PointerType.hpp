/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** PointerType node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct PointerType {
        std::unique_ptr<Processed::Node> baseType;
        Lexing::Token pointerAsterisk;
    };
}
