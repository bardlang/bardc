/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseNativeType class
*/

#pragma once

#include "BaseType.hpp"
#include "../DataPool.hpp"
#include <Bardlang/exceptions.hpp>
#include <optional>
#include <cassert>
#include <cstring>


namespace Bardlang::Compiling::Types {
    template <typename T, const char* N>
    class BaseNativeType : public BaseType {
        using NativeType = T;

        std::optional<NativeType> m_ConstantValue;

        public:
            BaseNativeType() noexcept : m_ConstantValue() {}

            inline std::string_view name() const noexcept override { return N; }
            inline std::size_t size() const noexcept override { return sizeof(NativeType); }

            inline bool isCompileConstant() const noexcept override { return m_ConstantValue.has_value(); }
            inline const std::uint8_t* constantValue() const noexcept override { return m_ConstantValue ? reinterpret_cast<const std::uint8_t*>(&*m_ConstantValue) : nullptr; }
            inline bool isCallable() const noexcept override { return false; }

            inline std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) noexcept override { emitOperation(IR::OpCode::ADD_INT, other, instructions); }
            inline std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) noexcept override { emitOperation(IR::OpCode::SUB_INT, other, instructions); }
            inline std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) noexcept override { emitOperation(IR::OpCode::MUL_INT, other, instructions); }
            inline std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) noexcept override { emitOperation(IR::OpCode::DIV_INT, other, instructions); }
            inline std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) noexcept override { emitOperation(IR::OpCode::MOD_INT, other, instructions); }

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

            std::unique_ptr<IType> emitOperation(IR::OpCode baseInstruction, const IType& other, DataPool& instructions) const noexcept
            {
                IR::OpCode instruction = static_cast<IR::OpCode>(static_cast<int>(baseInstruction) + typeClass());
                instructions.emit(instruction);
                return clone();
            }
    };
}
