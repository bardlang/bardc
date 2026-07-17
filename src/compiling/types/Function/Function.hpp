/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Function Type class
*/

#pragma once

#include "../IBardlangType.hpp"
#include <IR/bytecode.hpp>


namespace Bardlang::Compiling::Types {
    class Function : public IBardlangType {
        static constexpr std::uint64_t DYNAMIC_CHUNK_ID = UINT64_MAX;

        IR::FunctionReference m_CompileTimeFunction;

        public:
            Function() noexcept;

            void setCompileFunction(const IR::FunctionReference& fnc) noexcept;

            inline std::string_view name() const noexcept override { return "function"; }
            inline std::size_t size() const noexcept override { return sizeof(IR::FunctionReference); }

            inline bool isCompileConstant() const noexcept override { return m_CompileTimeFunction.chunk != DYNAMIC_CHUNK_ID; }
            const std::uint8_t* constantValue() const noexcept override { return isCompileConstant() ? reinterpret_cast<const uint8_t*>(&m_CompileTimeFunction) : nullptr; }
            inline bool isCallable() const noexcept override { return true; }

            inline IR::OpCode addInstr() const noexcept override { return IR::OpCode::NO_OP; }
            inline IR::OpCode subInstr() const noexcept override { return IR::OpCode::NO_OP; }
            inline IR::OpCode mulInstr() const noexcept override { return IR::OpCode::NO_OP; }
            inline IR::OpCode divInstr() const noexcept override { return IR::OpCode::NO_OP; }
            inline IR::OpCode modInstr() const noexcept override { return IR::OpCode::NO_OP; }
            inline IR::OpCode cmpInstr() const noexcept override { return IR::OpCode::NO_OP; }

            inline unsigned int promotionLevel() const noexcept override { return 4; }

            inline std::unique_ptr<IBardlangType> clone() const override { return std::make_unique<Function>(); }
    };
}
