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
   src/compiling/types/Uint32/Uint32.cpp
   src/compiling/types/Uint64/Uint64.cpp
   src/compiling/Visitor/Visitor.cpp
   src/exceptions/AmbiguousFloatingDotException/AmbiguousFloatingDotException.cpp
   src/exceptions/BaseException/BaseException.cpp
   src/exceptions/CompileError/CompileError.cpp
   src/exceptions/ConstVariableAssignmentError/ConstVariableAssignmentError.cpp
   src/exceptions/DoubleDeclaredVariableException/DoubleDeclaredVariableException.cpp
   src/exceptions/IllegalCharacterException/IllegalCharacterException.cpp
   src/exceptions/LexerException/LexerException.cpp
   src/exceptions/RecoverableError/RecoverableError.cpp
   src/exceptions/SyntaxError/SyntaxError.cpp
   src/exceptions/UndeclaredVariableException/UndeclaredVariableException.cpp
   src/exceptions/UnknownTypeException/UnknownTypeException.cpp
   src/exceptions/UnmatchedQuotesException/UnmatchedQuotesException.cpp
   src/lexing/Lexer/Lexer.cpp
   src/lexing/SourceInfo/SourceInfo.cpp
   src/lexing/Token/Token.cpp
   src/parsing/nodes/BinaryOperationNode/BinaryOperationNode.cpp
   src/parsing/nodes/ContainerNode/ContainerNode.cpp
   src/parsing/nodes/FloatLiteralNode/FloatLiteralNode.cpp
   src/parsing/nodes/FunctionCallNode/FunctionCallNode.cpp
   src/parsing/nodes/FunctionDefinitionNode/FunctionDefinitionNode.cpp
   src/parsing/nodes/IntegerLiteralNode/IntegerLiteralNode.cpp
   src/parsing/nodes/StringLiteralNode/StringLiteralNode.cpp
   src/parsing/nodes/UnaryOperationNode/UnaryOperationNode.cpp
   src/parsing/nodes/VariableAccessNode/VariableAccessNode.cpp
   src/parsing/nodes/VariableAssignmentNode/VariableAssignmentNode.cpp
   src/parsing/nodes/VariableDeclarationNode/VariableDeclarationNode.cpp
   src/parsing/Parser/Parser.cpp
   src/utils/ASTPrinter/ASTPrinter.cpp
   src/utils/ErrorContainer/ErrorContainer.cpp
   src/utils/SourceFile/SourceFile.cpp
   src/main.cpp)

target_include_directories(bardlangc PUBLIC "include")
