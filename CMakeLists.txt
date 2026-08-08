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
   src/compiling/InstructionChunk/InstructionChunk.cpp
   src/compiling/types/Bool/Bool.cpp
   src/compiling/types/Char/Char.cpp
   src/compiling/types/Float32/Float32.cpp
   src/compiling/types/Float64/Float64.cpp
   src/compiling/types/Function/Function.cpp
   src/compiling/types/Int32/Int32.cpp
   src/compiling/types/Int64/Int64.cpp
   src/compiling/types/LValue/LValue.cpp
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
   src/parsing/nodes/AmbiguousSymbolStatementNode/AmbiguousSymbolStatementNode.cpp
   src/parsing/nodes/BinaryOperationNode/BinaryOperationNode.cpp
   src/parsing/nodes/ContainerNode/ContainerNode.cpp
   src/parsing/nodes/FloatLiteralNode/FloatLiteralNode.cpp
   src/parsing/nodes/FunctionCallNode/FunctionCallNode.cpp
   src/parsing/nodes/FunctionDefinitionNode/FunctionDefinitionNode.cpp
   src/parsing/nodes/IntegerLiteralNode/IntegerLiteralNode.cpp
   src/parsing/nodes/PointerTypeNode/PointerTypeNode.cpp
   src/parsing/nodes/StringLiteralNode/StringLiteralNode.cpp
   src/parsing/nodes/TypeNode/TypeNode.cpp
   src/parsing/nodes/UnaryOperationNode/UnaryOperationNode.cpp
   src/parsing/nodes/VariableAccessNode/VariableAccessNode.cpp
   src/parsing/nodes/VariableAssignmentNode/VariableAssignmentNode.cpp
   src/parsing/nodes/VariableDeclarationNode/VariableDeclarationNode.cpp
   src/parsing/Parser/Parser.cpp
   src/parsing/passes/AmbiguityResolver/AmbiguityResolver.cpp
   src/parsing/passes/ASTPrinter/ASTPrinter.cpp
   src/utils/ErrorContainer/ErrorContainer.cpp
   src/utils/SourceFile/SourceFile.cpp
   src/utils/SourceInfo/SourceInfo.cpp
   src/main.cpp)

target_include_directories(bardlangc PUBLIC "include")
