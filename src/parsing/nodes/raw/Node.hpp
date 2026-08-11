/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Raw Node type
*/

#pragma once

#include <variant>


namespace Bardlang::Parsing::Nodes::Raw {
    struct AmbiguousSymbolStatement;
    struct BinaryOperation;
    struct Container;
    struct Float32Literal;
    struct FunctionCall;
    struct FunctionDefinition;
    struct Int32Literal;
    struct PointerType;
    struct StringLiteral;
    struct Type;
    struct UnaryOperation;
    struct VariableAccess;
    struct VariableAssignment;
    struct VariableDeclaration;

    using Node = std::variant<AmbiguousSymbolStatement,
                              BinaryOperation,
                              Container,
                              Float32Literal,
                              FunctionCall,
                              FunctionDefinition,
                              Int32Literal,
                              PointerType,
                              StringLiteral,
                              Type,
                              UnaryOperation,
                              VariableAccess,
                              VariableAssignment,
                              VariableDeclaration>;
}
