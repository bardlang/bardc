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
   src/compiling/Context/Context.cpp
   src/compiling/Function/Function.cpp
   src/compiling/InstructionChunk/InstructionChunk.cpp
   src/compiling/types/Bool/Bool.cpp
   src/compiling/types/Char/Char.cpp
   src/compiling/types/Float32/Float32.cpp
   src/compiling/types/Float64/Float64.cpp
   src/compiling/types/FunctionRef/FunctionRef.cpp
   src/compiling/types/Int32/Int32.cpp
   src/compiling/types/Int64/Int64.cpp
   src/compiling/types/Pointer/Pointer.cpp
   src/compiling/types/Uint32/Uint32.cpp
   src/compiling/types/Uint64/Uint64.cpp
   src/compiling/types/Void/Void.cpp
   src/compiling/Visitor/Visitor.cpp
   src/exceptions/AmbiguousFloatingDotException/AmbiguousFloatingDotException.cpp
   src/exceptions/CompilerException/CompilerException.cpp
   src/exceptions/Exception/Exception.cpp
   src/exceptions/IllegalCharacterException/IllegalCharacterException.cpp
   src/exceptions/IllegalWriteException/IllegalWriteException.cpp
   src/exceptions/LexerException/LexerException.cpp
   src/exceptions/RecoverableException/RecoverableException.cpp
   src/exceptions/RedeclaredSymbolException/RedeclaredSymbolException.cpp
   src/exceptions/SyntaxError/SyntaxError.cpp
   src/exceptions/UnknownSymbolException/UnknownSymbolException.cpp
   src/exceptions/UnknownTypeException/UnknownTypeException.cpp
   src/exceptions/UnmatchedQuotesException/UnmatchedQuotesException.cpp
   src/exceptions/UnsupportedConversionException/UnsupportedConversionException.cpp
   src/exceptions/UnsupportedOperationException/UnsupportedOperationException.cpp
   src/lexing/Lexer/Lexer.cpp
   src/lexing/streams/LexerTokenStream/LexerTokenStream.cpp
   src/lexing/streams/SpanTokenStream/SpanTokenStream.cpp
   src/lexing/streams/ITokenStream.hpp
   src/lexing/Token/Token.cpp
   src/parsing/nodes/processed/BinaryOperation/BinaryOperation.cpp
   src/parsing/nodes/processed/Container/Container.cpp
   src/parsing/nodes/processed/DynamicFunctionCall/DynamicFunctionCall.cpp
   src/parsing/nodes/processed/Float32Literal/Float32Literal.cpp
   src/parsing/nodes/processed/FloatCast/FloatCast.cpp
   src/parsing/nodes/processed/FunctionDefinition/FunctionDefinition.cpp
   src/parsing/nodes/processed/Int32Literal/Int32Literal.cpp
   src/parsing/nodes/processed/IntCast/IntCast.cpp
   src/parsing/nodes/processed/PointerType/PointerType.cpp
   src/parsing/nodes/processed/Return/Return.cpp
   src/parsing/nodes/processed/StaticFunctionCall/StaticFunctionCall.cpp
   src/parsing/nodes/processed/StringLiteral/StringLiteral.cpp
   src/parsing/nodes/processed/Type/Type.cpp
   src/parsing/nodes/processed/UintCast/UintCast.cpp
   src/parsing/nodes/processed/UnaryOperation/UnaryOperation.cpp
   src/parsing/nodes/processed/VariableAccess/VariableAccess.cpp
   src/parsing/nodes/processed/VariableAssignment/VariableAssignment.cpp
   src/parsing/nodes/processed/VariableDeclaration/VariableDeclaration.cpp
   src/parsing/nodes/raw/AmbiguousSymbolStatement/AmbiguousSymbolStatement.cpp
   src/parsing/nodes/raw/BinaryOperation/BinaryOperation.cpp
   src/parsing/nodes/raw/Container/Container.cpp
   src/parsing/nodes/raw/Float32Literal/Float32Literal.cpp
   src/parsing/nodes/raw/FunctionCall/FunctionCall.cpp
   src/parsing/nodes/raw/FunctionDefinition/FunctionDefinition.cpp
   src/parsing/nodes/raw/Int32Literal/Int32Literal.cpp
   src/parsing/nodes/raw/PointerType/PointerType.cpp
   src/parsing/nodes/raw/Return/Return.cpp
   src/parsing/nodes/raw/StringLiteral/StringLiteral.cpp
   src/parsing/nodes/raw/Type/Type.cpp
   src/parsing/nodes/raw/UnaryOperation/UnaryOperation.cpp
   src/parsing/nodes/raw/VariableAccess/VariableAccess.cpp
   src/parsing/nodes/raw/VariableAssignment/VariableAssignment.cpp
   src/parsing/nodes/raw/VariableDeclaration/VariableDeclaration.cpp
   src/parsing/Parser/Parser.cpp
   src/parsing/passes/AmbiguityResolver/AmbiguityResolver.cpp
   src/parsing/passes/ASTPrinter/ASTPrinter.cpp
   src/parsing/passes/InformationRetriever/InformationRetriever.cpp
   src/parsing/passes/NodeProcessor/NodeProcessor.cpp
   src/types/BaseIntegralType/BaseIntegralType.cpp
   src/types/BaseIntegralType/BaseIntegralType.hpp
   src/types/BaseNumericType/BaseNumericType.cpp
   src/types/BaseNumericType/BaseNumericType.hpp
   src/types/Bool/Bool.cpp
   src/types/Bool/Bool.hpp
   src/types/BaseType.hpp
   src/types/IType.hpp
   src/utils/ErrorContainer/ErrorContainer.cpp
   src/utils/SourceFile/SourceFile.cpp
   src/utils/SourceInfo/SourceInfo.cpp
   src/main.cpp)

target_include_directories(bardlangc PUBLIC "include")
