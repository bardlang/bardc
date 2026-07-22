/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseNumericType class
*/

#pragma once

#include "BaseType.hpp"
#include "../DataPool.hpp"
#include <Bardlang/exceptions.hpp>
#include <optional>
#include <cassert>
#include <cstring>


namespace Bardlang::Compiling::Types {
    class INumericType : public BaseType {
        public:
            enum class InstructionType {
                INT = 0,
                UINT,
                FLOAT,
            };

            /**
             * Bardlang promotion levels.
             *
             * Note:
             * Order matters!
             * Values with lower promotion
             * level get automatically cast
             * into values of higher promotion
             * level when present in a binary
             * operation.
             */
            enum PromotionLevel {
                BOOL = 0,
                CHAR,
                UINT32,
                INT32,
                FLOAT32,
                UINT64,
                INT64,
                FLOAT64,
            };

        public:
            virtual unsigned int promotionLevel() const noexcept = 0;
            virtual InstructionType typeClass() const noexcept = 0;
    };

    template <typename T, const char* N>
    class BaseNumericType : public INumericType {
        using NativeType = T;

        std::optional<NativeType> m_ConstantValue;

        public:
            BaseNumericType() noexcept : m_ConstantValue() {}

            inline std::string_view name() const noexcept override { return N; }
            inline std::size_t size() const noexcept override { return sizeof(NativeType); }

            inline bool isCompileConstant() const noexcept override { return m_ConstantValue.has_value(); }
            inline const std::uint8_t* constantValue() const noexcept override { return m_ConstantValue ? reinterpret_cast<const std::uint8_t*>(&*m_ConstantValue) : nullptr; }

            inline void setConstantValue(NativeType value)
            {
                // developer error: constant value cannot be replaced
                assert(!m_ConstantValue.has_value());
                m_ConstantValue = value;
            }

            inline std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) const noexcept override { return emitOperation(IR::OpCode::ADD_INT, other, instructions); }
            inline std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) const noexcept override { return emitOperation(IR::OpCode::SUB_INT, other, instructions); }
            inline std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) const noexcept override { return emitOperation(IR::OpCode::MUL_INT, other, instructions); }
            inline std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) const noexcept override { return emitOperation(IR::OpCode::DIV_INT, other, instructions); }
            inline std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) const noexcept override { return emitOperation(IR::OpCode::MOD_INT, other, instructions); }

            /**
             * Casts the current value to the
             * specified type (if possible).
             */
            bool emitCast(const IType& toType, DataPool& instructions) const noexcept override
            {
                const INumericType* toNumeric = dynamic_cast<const INumericType*>(&toType);
                if (!toNumeric)
                    return false;  // conversion not possible

                switch (typeClass()) {
                    case InstructionType::INT: emitIntCast(*toNumeric, instructions); break;
                    case InstructionType::UINT: emitUintCast(*toNumeric, instructions); break;
                    case InstructionType::FLOAT: emitFloatCast(*toNumeric, instructions); break;
                    default: return false;
                }

                instructions.emit<std::uint16_t>(size());
                instructions.emit<std::uint16_t>(toType.size());
                return true;
            }

        private:
            void emitIntCast(const INumericType& toType, DataPool& instructions) const noexcept
            {
                switch (toType.typeClass()) {
                    case InstructionType::INT: instructions.emit(IR::OpCode::CAST_INT_INT); return;
                    case InstructionType::UINT: instructions.emit(IR::OpCode::CAST_INT_UINT); return;
                    case InstructionType::FLOAT: instructions.emit(IR::OpCode::CAST_INT_FLOAT); return;
                }
            }

            void emitUintCast(const INumericType& toType, DataPool& instructions) const noexcept
            {
                switch (toType.typeClass()) {
                    case InstructionType::INT: instructions.emit(IR::OpCode::CAST_UINT_INT); return;
                    case InstructionType::UINT: instructions.emit(IR::OpCode::CAST_UINT_UINT); return;
                    case InstructionType::FLOAT: instructions.emit(IR::OpCode::CAST_UINT_FLOAT); return;
                }
            }

            void emitFloatCast(const INumericType& toType, DataPool& instructions) const noexcept
            {
                switch (toType.typeClass()) {
                    case InstructionType::INT: instructions.emit(IR::OpCode::CAST_FLOAT_INT); return;
                    case InstructionType::UINT: instructions.emit(IR::OpCode::CAST_FLOAT_UINT); return;
                    case InstructionType::FLOAT: instructions.emit(IR::OpCode::CAST_FLOAT_FLOAT); return;
                }
            }

            /**
             * Normalizes the type of `this` and `other`,
             * emitting upcasts if needed.
             */
            std::unique_ptr<IType> normalizeTypes(const IType& other, DataPool& instructions) const
            {
                auto otherNumeric = dynamic_cast<const INumericType*>(&other);
                if (!otherNumeric)
                    return nullptr;  // conversion impossible

                std::unique_ptr<IType> resultType = promotionLevel() >= otherNumeric->promotionLevel()
                    ? clone()
                    : other.clone();

                if (otherNumeric->promotionLevel() < promotionLevel()) {
                    // our type is ranked higher, so the other type needs
                    // to be promoted to our type using a cast
                    other.emitCast(*resultType, instructions);
                } else if (otherNumeric->promotionLevel() > promotionLevel()) {
                    // our type is ranked lower, so our type needs
                    // to be promoted to the other type, but since our
                    // value isn't on the top of the stack, we need to
                    // swap first
                    instructions.emit(IR::OpCode::SWAP);
                    instructions.emit<std::uint16_t>(other.size());
                    instructions.emit<std::uint16_t>(size());
                    emitCast(*resultType, instructions);
                }

                return resultType;
            }

            std::unique_ptr<IType> emitOperation(IR::OpCode baseInstruction, const IType& other, DataPool& instructions) const
            {
                std::unique_ptr<IType> resultType = normalizeTypes(other, instructions);
                if (!resultType)
                    return resultType;  // operation not possible; return nullptr

                INumericType* resultNb = dynamic_cast<INumericType*>(resultType.get());
                assert(resultNb != nullptr);  // should be impossible

                IR::OpCode instruction = static_cast<IR::OpCode>(static_cast<int>(baseInstruction) + static_cast<int>(resultNb->typeClass()));
                instructions.emit(instruction);
                return resultType;
            }
    };
}
