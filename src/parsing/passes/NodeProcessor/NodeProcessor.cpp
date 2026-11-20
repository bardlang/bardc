/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** NodeProcessor class
*/

#include "NodeProcessor.hpp"
#include <Bardlang/parsing.hpp>
#include <Bardlang/exceptions.hpp>


using namespace Bardlang::Parsing::Nodes;


Bardlang::Parsing::Passes::NodeProcessor::NodeProcessor(const Utils::TypeMap& types) noexcept
    : m_Types(types)
{

}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::AmbiguousSymbolStatement& node) -> std::unique_ptr<Node>
{
    throw Exceptions::Exception("NodeProcessor: developer error: impossible state (ambiguous symbol stmt node)");
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::BinaryOperation& node) -> std::unique_ptr<Node>
{
    // TODO: automatically insert type casts
    // or throw type errors where required
    return makeNodePtr<BinaryOperation>(node.op, visit(node.lhs), visit(node.rhs));
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::Cast& node) -> std::unique_ptr<Node>
{
    throw Exceptions::Exception("not implemented");  // FIXME
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::Container& node) -> std::unique_ptr<Node>
{
    auto containerPtr = makeNodePtr<Container>();
    auto& container = std::get<Container>(*containerPtr);

    for (auto& element : node.nodes) {
        container.nodes.push_back(visit(element));
    }

    return containerPtr;
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::Float32Literal& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<Float32Literal>(node);
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::FunctionCall& node) -> std::unique_ptr<Node>
{
    std::vector<std::unique_ptr<Node>> arguments;
    for (auto& element : node.arguments) {
        arguments.push_back(visit(element));
    }

    // If a function call is just:
    // `<function name> '(' <args> ')'`
    // then we may use a static function
    // call instruction and skip an indirection.
    Raw::VariableAccess* fncName = std::get_if<Raw::VariableAccess>(node.function.get());
    if (!fncName)
        return makeNodePtr<DynamicFunctionCall>(visit(node.function), std::move(arguments));

    // TODO: ensure the identifier isn't
    // shadowed by a local variable.

    // The Raw::VariableAccess node may
    // be for a variable, in which case
    // the indirection can't be skipped.
    // return m_Functions.contains(fncName->identifier.lexeme)
    //     ? makeNodePtr<StaticFunctionCall>(std::move(fncName->identifier), std::move(arguments))
    //     : makeNodePtr<DynamicFunctionCall>(visit(node.function), std::move(arguments));
    return nullptr;
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::FunctionDefinition& node) -> std::unique_ptr<Node>
{
    std::vector<FunctionDefinition::Parameter> parameters;
    for (auto& rawParam : node.parameters) {
        auto& param = parameters.emplace_back();
        param.type = visit(rawParam.type);
        param.name = std::move(rawParam.name);
    }

    return makeNodePtr<FunctionDefinition>(
        visit(node.returnType),
        std::move(node.name),
        std::move(parameters),
        visit(node.definition)
    );
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::Int32Literal& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<Int32Literal>(node);
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::PointerType& node) -> std::unique_ptr<Node>
{
    // return makeNodePtr<PointerType>(visit(node.baseType), node.pointerAsterisk);
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::Return& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<Return>(visit(node.value));
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::StringLiteral& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<StringLiteral>(node);
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::Type& node) -> std::unique_ptr<Node>
{
    // return makeNodePtr<Type>(node);
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::UnaryOperation& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<UnaryOperation>(node.op, visit(node.value));
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::VariableAccess& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<VariableAccess>(node);
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::VariableAssignment& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<VariableAssignment>(node.identifier, visit(node.value));
}

auto Bardlang::Parsing::Passes::NodeProcessor::operator()(Raw::VariableDeclaration& node) -> std::unique_ptr<Node>
{
    return makeNodePtr<VariableDeclaration>(visit(node.type), node.identifier, visit(node.initValue));
}

auto Bardlang::Parsing::Passes::NodeProcessor::visit(std::unique_ptr<Raw::Node>& node) -> std::unique_ptr<Node>
{
    if (!node)
        return nullptr;

    return std::visit(*this, *node);
}
