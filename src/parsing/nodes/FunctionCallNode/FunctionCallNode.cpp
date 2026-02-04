/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** FunctionCallNode
*/

#include "FunctionCallNode.hpp"
#include <Bardlang/parsing.hpp>


Bardlang::Parsing::Nodes::FunctionCallNode::FunctionCallNode(Nodes::NodePtr&& fnc, std::vector<Nodes::NodePtr>&& args)
    : m_Function(std::move(fnc))
    , m_Arguments(std::move(args))
{

}

const Bardlang::Parsing::Nodes::Node& Bardlang::Parsing::Nodes::FunctionCallNode::getFnc() const
{
    return *m_Function;
}

const std::vector<Bardlang::Parsing::Nodes::NodePtr>& Bardlang::Parsing::Nodes::FunctionCallNode::getArgs() const
{
    return m_Arguments;
}
