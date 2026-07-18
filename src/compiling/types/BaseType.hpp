/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseType class
*/

#pragma once

#include "IBardlangType.hpp"
#include <Bardlang/exceptions.hpp>
#include <optional>
#include <cassert>
#include <cstring>


namespace Bardlang::Compiling::Types {
    template <typename T, const char* N>
    class BaseType : public IBardlangType {
        using NativeType = T;

        std::optional<NativeType> m_ConstantValue;

        public:
            BaseType() noexcept : m_ConstantValue() {}

            inline std::string_view name() const noexcept override { return N; }
            inline std::size_t size() const noexcept override { return sizeof(NativeType); }

            inline IR::OpCode addInstr() const noexcept override { return static_cast<IR::OpCode>(static_cast<int>(IR::OpCode::ADD_INT) + typeClass()); }
            inline IR::OpCode subInstr() const noexcept override { return static_cast<IR::OpCode>(static_cast<int>(IR::OpCode::SUB_INT) + typeClass()); }
            inline IR::OpCode mulInstr() const noexcept override { return static_cast<IR::OpCode>(static_cast<int>(IR::OpCode::MUL_INT) + typeClass()); }
            inline IR::OpCode divInstr() const noexcept override { return static_cast<IR::OpCode>(static_cast<int>(IR::OpCode::DIV_INT) + typeClass()); }
            inline IR::OpCode modInstr() const noexcept override { return static_cast<IR::OpCode>(static_cast<int>(IR::OpCode::MOD_INT) + typeClass()); }
            inline IR::OpCode cmpInstr() const noexcept override { return static_cast<IR::OpCode>(static_cast<int>(IR::OpCode::CMP_INT) + typeClass()); }

            inline bool isCompileConstant() const noexcept override { return m_ConstantValue.has_value(); }
            inline const std::uint8_t* constantValue() const noexcept override { return m_ConstantValue ? reinterpret_cast<const std::uint8_t*>(&*m_ConstantValue) : nullptr; }
            inline bool isCallable() const noexcept override { return false; }

            inline void setConstantValue(NativeType value)
            {
                // developer error: constant value cannot be replaced
                assert(!m_ConstantValue.has_value());
                m_ConstantValue = value;
            }


        protected:
            enum InstructionType {
                INT = 0,
                UINT,
                FLOAT,
            };

        private:
            virtual InstructionType typeClass() const noexcept = 0;
    };
}
