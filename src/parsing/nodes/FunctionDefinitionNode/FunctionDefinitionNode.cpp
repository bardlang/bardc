/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** FunctionDefinitionNode
*/

#include "FunctionDefinitionNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::FunctionDefinitionNode::FunctionDefinitionNode(const Lexing::Token& type,
                                                                         const Lexing::Token& name,
                                                                         std::vector<FunctionParameter>&& params,
                                                                         Nodes::NodePtr&& definition)
    : m_Type(type)
    , m_Name(name)
    , m_Params(std::move(params))
    , m_Definition(std::move(definition))
{

}

/**
 * Returns the node containing the function's
 * body code block.
 *
 * Note:
 * Don't inline, as m_Definition is incomplete
 * in header file.
 */
const Bardlang::Parsing::Nodes::Node& Bardlang::Parsing::Nodes::FunctionDefinitionNode::getDefinition() const
{
    return *m_Definition;
}
