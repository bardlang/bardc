/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TypeRetriever class
*/

#include "TypeRetriever.hpp"
#include <Bardlang/parsing/nodes.hpp>


using namespace Bardlang::Parsing::Nodes;


auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::Type& node) -> std::unique_ptr<Raw::Node>
{
    return makeNodePtr<Raw::Type>(node);
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::PointerType& node) -> std::unique_ptr<Raw::Node>
{
    return makeNodePtr<Raw::PointerType>(std::visit(*this, *node.baseType), node.pointerAsterisk);
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::Int32Literal& node) -> std::unique_ptr<Raw::Node>
{
    return makeTypeNode("int32");
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::Float32Literal& node) -> std::unique_ptr<Raw::Node>
{
    return makeTypeNode("float32");
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::StringLiteral& node) -> std::unique_ptr<Raw::Node>
{
    return makeTypeNode("string");
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::VariableAccess& node) -> std::unique_ptr<Raw::Node>
{
    // TODO: keep track of variable declarations to determine type
    return nullptr;
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::FunctionCall& node) -> std::unique_ptr<Raw::Node>
{
    // TODO: keep track of function definitions and determine return type
    return nullptr;
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::BinaryOperation& node) -> std::unique_ptr<Raw::Node>
{
    auto leftType  = std::visit(*this, *node.lhs);
    auto rightType = std::visit(*this, *node.lhs);

    // if information is missing, we can't
    // determine the resulting type
    if (!leftType || !rightType)
        return nullptr;

    return nullptr;
}

auto Bardlang::Parsing::Passes::TypeRetriever::operator()(Raw::UnaryOperation& node) -> std::unique_ptr<Raw::Node>
{
    switch (node.op.type) {
        case Lexing::TokenType::OP_MUL: return nullptr;

        // Other unary operators don't affect type
        default: return std::visit(*this, *node.value);
    }
}

/* ------------------------------- Utilities ------------------------------ */

/**
 * Small utility function to make
 * raw type nodes in a simpler manner.
 */
auto Bardlang::Parsing::Passes::TypeRetriever::makeTypeNode(std::string_view type) -> std::unique_ptr<Raw::Node>
{
    return makeNodePtr<Raw::Type>(Lexing::Token{
        .type = Lexing::TokenType::SYMBOL,
        .lexeme = std::string(type),
        .source = { .index = 0, .length = 1 },
    });
}

/**
 * Determines whether a type `from` can
 * be implicitly converted to another
 * type `to`.
 */
bool Bardlang::Parsing::Passes::TypeRetriever::canConvert(const Raw::Node& from, const Raw::Node& to)
{
    const Raw::Type* baseType = std::get_if<Raw::Type>(&from);
    if (baseType)
        return canConvertType(*baseType, to);

    const Raw::PointerType* pointerType = std::get_if<Raw::PointerType>(&from);
    if (pointerType)
        return canConvertPointer(*pointerType, to);

    return false;
}

/**
 * Determines whether a non-pointer type
 * `from` can be implicitly converted to
 * another type `to`.
 */
bool Bardlang::Parsing::Passes::TypeRetriever::canConvertType(const Raw::Type& from, const Raw::Node& to)
{
    return false;
}

/**
 * Determines whether a pointer type
 * `from` can be implicitly converted to
 * another type `to`.
 */
bool Bardlang::Parsing::Passes::TypeRetriever::canConvertPointer(const Raw::PointerType& from, const Raw::Node& to)
{
    return false;
}
