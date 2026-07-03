/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler Context class
*/

#pragma once

#include <Bardlang/exceptions.hpp>
#include <Bardlang/utils.hpp>
#include <IR/bytecode.hpp>
#include <unordered_map>
#include <ostream>
#include <vector>


namespace Bardlang::Compiling {
    class Context {
        std::ostream& m_Output;
        std::ostream::pos_type m_HeaderPos;

        IR::Header m_Header;
        IR::InstructionChunkHeader m_InstructionHeader;
        std::vector<std::uint8_t> m_CurrentInstructions;

        std::unordered_map<std::string, std::uint32_t> m_FunctionIds;

        public:
            Context(std::ostream& output);

            // Note: the use of std::string instead
            // of std::string_view is unfortunate,
            // but std::unordered_map would construct
            // a new std::string anyway (unfortunately).
            inline std::uint32_t chunkId(const std::string& name) { return m_FunctionIds.at(name); }
            void setChunkName(const std::string& name);

            void writeHeader();
            void writeChunk();

            inline void writeInstruction(IR::OpCode code)
            {
                m_CurrentInstructions.push_back(static_cast<uint8_t>(code));
            }

            template <Utils::NumberType T>
            void writeArgument(T value)
            {
                uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
                for (unsigned int i = 0; i < sizeof(T); i++)
                    m_CurrentInstructions.push_back(value[i]);
            }

        private:
            inline std::ostream::pos_type getOutputPos()
            {
                auto currentPos = m_Output.tellp();
                if (currentPos < 0)
                    throw Exceptions::CompileError("failed to retrieve current file position");
                return currentPos;
            }

            inline void setOutputPos(std::ostream::pos_type pos)
            {
                if (!m_Output.seekp(m_HeaderPos))
                    throw Exceptions::CompileError("failed to seek output stream");
            }
    };
}
