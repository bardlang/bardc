/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Raw Node variant
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <variant>
#include <memory>


namespace Bardlang::Parsing::Nodes::Raw {
    struct AmbiguousSymbolStatement;
    struct BinaryOperation;
    struct Cast;
    struct Container;
    struct Float32Literal;
    struct FunctionCall;
    struct FunctionDefinition;
    struct Int32Literal;
    struct PointerType;
    struct Return;
    struct StringLiteral;
    struct Type;
    struct UnaryOperation;
    struct VariableAccess;
    struct VariableAssignment;
    struct VariableDeclaration;

    using Node = std::variant<AmbiguousSymbolStatement,
                              BinaryOperation,
                              Cast,
                              Container,
                              Float32Literal,
                              FunctionCall,
                              FunctionDefinition,
                              Int32Literal,
                              PointerType,
                              Return,
                              StringLiteral,
                              Type,
                              UnaryOperation,
                              VariableAccess,
                              VariableAssignment,
                              VariableDeclaration>;
}

namespace Bardlang::Parsing::Nodes {
    template<Utils::VariantOf<Raw::Node> T, typename... Args>
    inline std::unique_ptr<Raw::Node> makeNodePtr(Args&&... args)
    {
        return std::make_unique<Raw::Node>(T(std::forward<Args>(args)...));
    }
}
