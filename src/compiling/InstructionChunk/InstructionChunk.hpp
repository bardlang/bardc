/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** InstructionChunk struct
*/

#pragma once

#include "../BardlangType.hpp"
#include "../ConstantPool.hpp"
#include <IR/bytecode.hpp>
#include <map>


namespace Bardlang::Compiling {
    struct InstructionChunk {
        ConstantPool constants;
        DataPool instructions;
        std::map<std::string, BardlangType> variables;

        IR::InstructionChunkHeader header() const noexcept;
        std::size_t variableId(const std::string& name) const;

        void write(std::ostream& output) const;
    };
}
