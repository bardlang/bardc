/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FunctionDefinition node
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct FunctionDefinition {
        struct Parameter {
            std::unique_ptr<Processed::Node> type;
            Lexing::Token name;
        };

        std::unique_ptr<Processed::Node> returnType;
        Lexing::Token name;
        std::vector<Parameter> parameters;
        std::unique_ptr<Processed::Node> definition;
    };
}
