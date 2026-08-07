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
#include <vector>
#include <span>


namespace Bardlang::Parsing::Nodes {
    class FunctionDefinitionNode {
        public:
            struct FunctionParameter {
                Lexing::Token type;
                Lexing::Token name;
            };

        private:
            Lexing::Token m_Type;
            Lexing::Token m_Name;
            std::vector<FunctionParameter> m_Params;
            Nodes::NodePtr m_Definition;

        public:
            FunctionDefinitionNode(const Lexing::Token& type,
                                   const Lexing::Token& name,
                                   std::vector<FunctionParameter>&& params,
                                   Nodes::NodePtr&& definition);

            inline const Lexing::Token& getType() const { return m_Type; }
            inline const Lexing::Token& getName() const { return m_Name; }
            inline std::span<const FunctionParameter> getParams() const { return m_Params; }

            const Nodes::NodePtr& getDefinition() const { return m_Definition; }
            Nodes::NodePtr& getDefinition() { return m_Definition; }
    };
}
