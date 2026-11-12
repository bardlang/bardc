##
## EPITECH PROJECT, 2026
## Project - Bardlang
## File description:
## Main CMake file
##

cmake_minimum_required(VERSION 3.15)

project(Bardlang-Compiler VERSION 1.0
                           DESCRIPTION "Official Bardlang Compiler"
                           LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

# Add custom asan build type to run the address sanitizer:
if(CMAKE_BUILD_TYPE MATCHES "Asan")
    set(
        CMAKE_CXX_FLAGS
        "${CMAKE_CXX_FLAGS} -g -fsanitize=address"
    )
endif()


add_executable(bardlangc
    src/compiling/Compiler/Compiler.cpp
    src/compiling/Compiler/Compiler.hpp
    src/compiling/Context/Context.cpp
    src/compiling/Context/Context.hpp
    src/compiling/Function/Function.cpp
    src/compiling/Function/Function.hpp
    src/compiling/InstructionChunk/InstructionChunk.cpp
    src/compiling/InstructionChunk/InstructionChunk.hpp
    src/compiling/types/Bool/Bool.cpp
    src/compiling/types/Bool/Bool.hpp
    src/compiling/types/Char/Char.cpp
    src/compiling/types/Char/Char.hpp
    src/compiling/types/Float32/Float32.cpp
    src/compiling/types/Float32/Float32.hpp
    src/compiling/types/Float64/Float64.cpp
    src/compiling/types/Float64/Float64.hpp
    src/compiling/types/FunctionRef/FunctionRef.cpp
    src/compiling/types/FunctionRef/FunctionRef.hpp
    src/compiling/types/Int32/Int32.cpp
    src/compiling/types/Int32/Int32.hpp
    src/compiling/types/Int64/Int64.cpp
    src/compiling/types/Int64/Int64.hpp
    src/compiling/types/Pointer/Pointer.cpp
    src/compiling/types/Pointer/Pointer.hpp
    src/compiling/types/Uint32/Uint32.cpp
    src/compiling/types/Uint32/Uint32.hpp
    src/compiling/types/Uint64/Uint64.cpp
    src/compiling/types/Uint64/Uint64.hpp
    src/compiling/types/Void/Void.cpp
    src/compiling/types/Void/Void.hpp
    src/compiling/Visitor/Visitor.cpp
    src/compiling/Visitor/Visitor.hpp
    src/exceptions/AmbiguousFloatingDotException/AmbiguousFloatingDotException.cpp
    src/exceptions/AmbiguousFloatingDotException/AmbiguousFloatingDotException.hpp
    src/exceptions/CompilerException/CompilerException.cpp
    src/exceptions/CompilerException/CompilerException.hpp
    src/exceptions/Exception/Exception.cpp
    src/exceptions/Exception/Exception.hpp
    src/exceptions/IllegalCharacterException/IllegalCharacterException.cpp
    src/exceptions/IllegalCharacterException/IllegalCharacterException.hpp
    src/exceptions/IllegalWriteException/IllegalWriteException.cpp
    src/exceptions/IllegalWriteException/IllegalWriteException.hpp
    src/exceptions/LexerException/LexerException.cpp
    src/exceptions/LexerException/LexerException.hpp
    src/exceptions/RecoverableException/RecoverableException.cpp
    src/exceptions/RecoverableException/RecoverableException.hpp
    src/exceptions/RedeclaredSymbolException/RedeclaredSymbolException.cpp
    src/exceptions/RedeclaredSymbolException/RedeclaredSymbolException.hpp
    src/exceptions/SyntaxError/SyntaxError.cpp
    src/exceptions/SyntaxError/SyntaxError.hpp
    src/exceptions/UnknownSymbolException/UnknownSymbolException.cpp
    src/exceptions/UnknownSymbolException/UnknownSymbolException.hpp
    src/exceptions/UnknownTypeException/UnknownTypeException.cpp
    src/exceptions/UnknownTypeException/UnknownTypeException.hpp
    src/exceptions/UnmatchedQuotesException/UnmatchedQuotesException.cpp
    src/exceptions/UnmatchedQuotesException/UnmatchedQuotesException.hpp
    src/exceptions/UnsupportedConversionException/UnsupportedConversionException.cpp
    src/exceptions/UnsupportedConversionException/UnsupportedConversionException.hpp
    src/exceptions/UnsupportedOperationException/UnsupportedOperationException.cpp
    src/exceptions/UnsupportedOperationException/UnsupportedOperationException.hpp
    src/lexing/Lexer/Lexer.cpp
    src/lexing/Lexer/Lexer.hpp
    src/lexing/streams/LexerTokenStream/LexerTokenStream.cpp
    src/lexing/streams/LexerTokenStream/LexerTokenStream.hpp
    src/lexing/streams/SpanTokenStream/SpanTokenStream.cpp
    src/lexing/streams/SpanTokenStream/SpanTokenStream.hpp
    src/lexing/streams/ITokenStream.hpp
    src/lexing/streams/ITokenStream.hpp
    src/lexing/Token/Token.cpp
    src/lexing/Token/Token.hpp
    src/parsing/nodes/processed/BinaryOperation/BinaryOperation.cpp
    src/parsing/nodes/processed/BinaryOperation/BinaryOperation.hpp
    src/parsing/nodes/processed/Container/Container.cpp
    src/parsing/nodes/processed/Container/Container.hpp
    src/parsing/nodes/processed/DynamicFunctionCall/DynamicFunctionCall.cpp
    src/parsing/nodes/processed/DynamicFunctionCall/DynamicFunctionCall.hpp
    src/parsing/nodes/processed/Float32Literal/Float32Literal.cpp
    src/parsing/nodes/processed/Float32Literal/Float32Literal.hpp
    src/parsing/nodes/processed/FloatCast/FloatCast.cpp
    src/parsing/nodes/processed/FloatCast/FloatCast.hpp
    src/parsing/nodes/processed/FunctionDefinition/FunctionDefinition.cpp
    src/parsing/nodes/processed/FunctionDefinition/FunctionDefinition.hpp
    src/parsing/nodes/processed/Int32Literal/Int32Literal.cpp
    src/parsing/nodes/processed/Int32Literal/Int32Literal.hpp
    src/parsing/nodes/processed/IntCast/IntCast.cpp
    src/parsing/nodes/processed/IntCast/IntCast.hpp
    src/parsing/nodes/processed/PointerType/PointerType.cpp
    src/parsing/nodes/processed/PointerType/PointerType.hpp
    src/parsing/nodes/processed/Return/Return.cpp
    src/parsing/nodes/processed/Return/Return.hpp
    src/parsing/nodes/processed/StaticFunctionCall/StaticFunctionCall.cpp
    src/parsing/nodes/processed/StaticFunctionCall/StaticFunctionCall.hpp
    src/parsing/nodes/processed/StringLiteral/StringLiteral.cpp
    src/parsing/nodes/processed/StringLiteral/StringLiteral.hpp
    src/parsing/nodes/processed/Type/Type.cpp
    src/parsing/nodes/processed/Type/Type.hpp
    src/parsing/nodes/processed/UintCast/UintCast.cpp
    src/parsing/nodes/processed/UintCast/UintCast.hpp
    src/parsing/nodes/processed/UnaryOperation/UnaryOperation.cpp
    src/parsing/nodes/processed/UnaryOperation/UnaryOperation.hpp
    src/parsing/nodes/processed/VariableAccess/VariableAccess.cpp
    src/parsing/nodes/processed/VariableAccess/VariableAccess.hpp
    src/parsing/nodes/processed/VariableAssignment/VariableAssignment.cpp
    src/parsing/nodes/processed/VariableAssignment/VariableAssignment.hpp
    src/parsing/nodes/processed/VariableDeclaration/VariableDeclaration.cpp
    src/parsing/nodes/processed/VariableDeclaration/VariableDeclaration.hpp
    src/parsing/nodes/raw/AmbiguousSymbolStatement/AmbiguousSymbolStatement.cpp
    src/parsing/nodes/raw/AmbiguousSymbolStatement/AmbiguousSymbolStatement.hpp
    src/parsing/nodes/raw/BinaryOperation/BinaryOperation.cpp
    src/parsing/nodes/raw/BinaryOperation/BinaryOperation.hpp
    src/parsing/nodes/raw/Container/Container.cpp
    src/parsing/nodes/raw/Container/Container.hpp
    src/parsing/nodes/raw/Float32Literal/Float32Literal.cpp
    src/parsing/nodes/raw/Float32Literal/Float32Literal.hpp
    src/parsing/nodes/raw/FunctionCall/FunctionCall.cpp
    src/parsing/nodes/raw/FunctionCall/FunctionCall.hpp
    src/parsing/nodes/raw/FunctionDefinition/FunctionDefinition.cpp
    src/parsing/nodes/raw/FunctionDefinition/FunctionDefinition.hpp
    src/parsing/nodes/raw/Int32Literal/Int32Literal.cpp
    src/parsing/nodes/raw/Int32Literal/Int32Literal.hpp
    src/parsing/nodes/raw/PointerType/PointerType.cpp
    src/parsing/nodes/raw/PointerType/PointerType.hpp
    src/parsing/nodes/raw/Return/Return.cpp
    src/parsing/nodes/raw/Return/Return.hpp
    src/parsing/nodes/raw/StringLiteral/StringLiteral.cpp
    src/parsing/nodes/raw/StringLiteral/StringLiteral.hpp
    src/parsing/nodes/raw/Type/Type.cpp
    src/parsing/nodes/raw/Type/Type.hpp
    src/parsing/nodes/raw/UnaryOperation/UnaryOperation.cpp
    src/parsing/nodes/raw/UnaryOperation/UnaryOperation.hpp
    src/parsing/nodes/raw/VariableAccess/VariableAccess.cpp
    src/parsing/nodes/raw/VariableAccess/VariableAccess.hpp
    src/parsing/nodes/raw/VariableAssignment/VariableAssignment.cpp
    src/parsing/nodes/raw/VariableAssignment/VariableAssignment.hpp
    src/parsing/nodes/raw/VariableDeclaration/VariableDeclaration.cpp
    src/parsing/nodes/raw/VariableDeclaration/VariableDeclaration.hpp
    src/parsing/Parser/Parser.cpp
    src/parsing/Parser/Parser.hpp
    src/parsing/passes/AmbiguityResolver/AmbiguityResolver.cpp
    src/parsing/passes/AmbiguityResolver/AmbiguityResolver.hpp
    src/parsing/passes/ASTPrinter/ASTPrinter.cpp
    src/parsing/passes/ASTPrinter/ASTPrinter.hpp
    src/parsing/passes/InformationRetriever/InformationRetriever.cpp
    src/parsing/passes/InformationRetriever/InformationRetriever.hpp
    src/parsing/passes/NodeProcessor/NodeProcessor.cpp
    src/parsing/passes/NodeProcessor/NodeProcessor.hpp
    src/types/BaseFloatingPointType/BaseFloatingPointType.cpp
    src/types/BaseFloatingPointType/BaseFloatingPointType.hpp
    src/types/BaseIntegralType/BaseIntegralType.cpp
    src/types/BaseIntegralType/BaseIntegralType.hpp
    src/types/BaseNumericType/BaseNumericType.cpp
    src/types/BaseNumericType/BaseNumericType.hpp
    src/types/Bool/Bool.cpp
    src/types/Bool/Bool.hpp
    src/types/Char/Char.cpp
    src/types/Char/Char.hpp
    src/types/Float32/Float32.cpp
    src/types/Float32/Float32.hpp
    src/types/Int32/Int32.cpp
    src/types/Int32/Int32.hpp
    src/types/Int8/Int8.cpp
    src/types/Int8/Int8.hpp
    src/types/Uint32/Uint32.cpp
    src/types/Uint32/Uint32.hpp
    src/types/Uint8/Uint8.cpp
    src/types/Uint8/Uint8.hpp
    src/types/Void/Void.cpp
    src/types/Void/Void.hpp
    src/types/BaseType.hpp
    src/types/IType.hpp
    src/utils/ErrorContainer/ErrorContainer.cpp
    src/utils/ErrorContainer/ErrorContainer.hpp
    src/utils/SourceFile/SourceFile.cpp
    src/utils/SourceFile/SourceFile.hpp
    src/utils/SourceInfo/SourceInfo.cpp
    src/utils/SourceInfo/SourceInfo.hpp
    src/utils/TypeMap/TypeMap.cpp
    src/utils/TypeMap/TypeMap.hpp
    src/main.cpp)

target_include_directories(bardlangc PUBLIC "include")
