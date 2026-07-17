/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** InstructionChunk struct
*/

#pragma once

#include "../ConstantPool.hpp"
#include "../types/IBardlangType.hpp"
#include <Bardlang/utils.hpp>
#include <IR/bytecode.hpp>
#include <map>


namespace Bardlang::Compiling {
    struct InstructionChunk {
        static constexpr std::size_t UNKNOWN_VARIABLE = UINT64_MAX;

        ConstantPool constants;
        DataPool instructions;
        std::map<std::string, std::unique_ptr<IBardlangType>> variables;

        IR::InstructionChunkHeader header() const noexcept;
        std::size_t variableId(const std::string& name) const noexcept;

        void write(std::ostream& output) const;

        std::size_t totalVariableSize() const noexcept;
    };
}
