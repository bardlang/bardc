/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler Context class
*/

#pragma once

#include "../InstructionChunk/InstructionChunk.hpp"
#include "../Function/Function.hpp"
#include <Bardlang/compiling/types.hpp>
#include <Bardlang/exceptions.hpp>
#include <Bardlang/utils.hpp>
#include <IR/bytecode.hpp>
#include <ostream>
#include <vector>


namespace Bardlang::Compiling {
    class Context {
        using TypeContainer = Utils::CloneFactory<IType>;

        // Use Linux' default 8192 KiB stack size as default
        static constexpr std::size_t DEFAULT_STACK_SIZE = 8'388'608;

        IR::Header m_Header;
        std::unordered_map<std::string, Function> m_Functions;
        std::vector<InstructionChunk> m_Chunks;
        InstructionChunk* m_CurrentChunk;

        public:
            Utils::ErrorContainer& errors;
            TypeContainer types;

        public:
            Context(Utils::ErrorContainer& container);

            inline InstructionChunk& currentChunk() noexcept { return *m_CurrentChunk; }
            inline const InstructionChunk& currentChunk() const noexcept { return *m_CurrentChunk; }

            const Function& getFunction(const Lexing::Token& name) const;

            VariableRef getVariable(const Lexing::Token& name) const;
            VariableRef getVariable(const std::string& name) const;
            bool variableExists(const std::string& name) const;

            bool isFunctionDefined(const std::string& name) const { return m_Functions.contains(name); }
            void newFunction(std::string_view name, std::unique_ptr<IType>&& returnType, std::vector<Function::Parameter>&& params);

            void write(std::ostream& output) const;

        private:
            void newFunctionUnsafe(std::string_view name, std::unique_ptr<IType>&& returnType, std::vector<Function::Parameter>&& params);
            void loadDefaultTypes();
    };
}
