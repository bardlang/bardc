/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Processed Node variant
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <variant>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct BinaryOperation;
    struct Container;
    struct DynamicFunctionCall;
    struct Float32Literal;
    struct FloatCast;
    struct FunctionDefinition;
    struct Int32Literal;
    struct IntCast;
    struct PointerType;
    struct Return;
    struct StaticFunctionCall;
    struct StringLiteral;
    struct Type;
    struct UintCast;
    struct UnaryOperation;
    struct VariableAccess;
    struct VariableAssignment;
    struct VariableDeclaration;

    using Node = std::variant<BinaryOperation,
                              Container,
                              DynamicFunctionCall,
                              Float32Literal,
                              FloatCast,
                              FunctionDefinition,
                              Int32Literal,
                              IntCast,
                              PointerType,
                              Return,
                              StaticFunctionCall,
                              StringLiteral,
                              Type,
                              UintCast,
                              UnaryOperation,
                              VariableAccess,
                              VariableAssignment,
                              VariableDeclaration>;
}

namespace Bardlang::Parsing::Nodes {
    template<Utils::VariantOf<Processed::Node> T, typename... Args>
    inline std::unique_ptr<Processed::Node> makeNodePtr(Args&&... args)
    {
        return std::make_unique<Processed::Node>(T(std::forward<Args>(args)...));
    }
}
