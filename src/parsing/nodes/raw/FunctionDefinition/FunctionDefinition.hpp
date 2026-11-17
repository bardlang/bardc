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
#include <Bardlang/utils.hpp>
#include <memory>
#include <vector>


namespace Bardlang::Parsing::Nodes::Raw {
    struct FunctionDefinition {
        struct Parameter {
            std::unique_ptr<Node> type;
            Lexing::Token name;
        };

        std::unique_ptr<Node> returnType;
        Lexing::Token name;
        std::vector<Parameter> parameters;
        std::unique_ptr<Node> definition;
        Utils::TypeMap::ScopeID scope;
    };
}
