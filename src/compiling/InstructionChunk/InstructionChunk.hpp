/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** InstructionChunk class
*/

#pragma once

#include "../ConstantPool.hpp"
#include "../types/IBardlangType.hpp"
#include <Bardlang/utils.hpp>
#include <IR/bytecode.hpp>
#include <optional>
#include <map>


namespace Bardlang::Compiling {
    struct VariableRef {
        static constexpr std::size_t NO_ID = UINT64_MAX;

        const IBardlangType& value;
        std::size_t id;
    };

    class InstructionChunk {
        struct LocalVariable {
            std::unique_ptr<IBardlangType> value;
            std::size_t id;
        };

        private:
            std::map<std::string, LocalVariable> m_Variables;
            std::size_t m_NextId;

        public:
            ConstantPool constants;
            DataPool instructions;

        public:
            InstructionChunk() noexcept;

            IR::InstructionChunkHeader header() const noexcept;

            std::optional<VariableRef> getVariable(const std::string& name) const noexcept;
            std::optional<VariableRef> setVariable(const std::string& name, std::unique_ptr<IBardlangType>&& value);

            void write(std::ostream& output) const;

        private:
            std::size_t totalVariableSize() const noexcept;
    };
}
