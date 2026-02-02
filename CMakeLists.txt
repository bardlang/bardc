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
if(CMAKE_BUILD_TYPE MATCHES "asan")
   set(
      CMAKE_CXX_FLAGS
      "${CMAKE_CXX_FLAGS} -g -fsanitize=address -DMCS_ASAN_ACTIVE"
   )
endif()


add_executable(bardlangc
   src/main.cpp)

target_include_directories(bardlangc PUBLIC "../include")
