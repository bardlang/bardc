/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FunctionDefinitionNode
*/

#pragma once

#include "../Node.hpp"
#include <Bardlang/lexing.hpp>


namespace Bardlang::Parsing::Nodes {
    class FunctionDefinitionNode {
        Lexing::Token m_Type;
        Lexing::Token m_Name;
        // TODO: add params
        Nodes::NodePtr m_Definition;

        public:
            FunctionDefinitionNode(const Lexing::Token& type,
                                   const Lexing::Token& name,
                                   Nodes::NodePtr&& definition);

            inline const Lexing::Token& getType() const { return m_Type; }
            inline const Lexing::Token& getName() const { return m_Name; }

            const Nodes::Node& getDefinition() const;
    };
}
