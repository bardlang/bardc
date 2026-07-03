/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler Context class
*/

#pragma once

#include "../InstructionChunk/InstructionChunk.hpp"
#include <Bardlang/exceptions.hpp>
#include <Bardlang/utils.hpp>
#include <IR/bytecode.hpp>
#include <ostream>
#include <vector>


namespace Bardlang::Compiling {
    class Context {
        static constexpr std::size_t DEFAULT_STACK_SIZE = 2'147'483'648;

        std::ostream& m_Output;

        IR::Header m_Header;
        std::unordered_map<std::string, IR::FunctionReference> m_Functions;
        std::vector<InstructionChunk> m_Chunks;

        public:
            Context(std::ostream& output);

            inline InstructionChunk& currentChunk() noexcept { return m_Chunks.back(); }
            inline const InstructionChunk& currentChunk() const noexcept { return m_Chunks.back(); }

            bool isFunctionDefined(const std::string& name) const { return m_Functions.contains(name); }
            void newFunction(std::string_view name);
    };
}
