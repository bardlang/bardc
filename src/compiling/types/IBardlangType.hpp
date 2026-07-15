/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IBardlangType interface
*/

#pragma once

#include <IR/bytecode.hpp>
#include <string_view>
#include <memory>


namespace Bardlang::Compiling {
    class IBardlangType {
        public:
            virtual ~IBardlangType() = default;

            /**
             * Display name for the type, which
             * will be shown in compile-time
             * messages (usually warnings and
             * errors).
             */
            virtual std::string_view name() const noexcept = 0;

            /**
             * The size, in bytes, of the type.
             */
            virtual std::size_t size() const noexcept = 0;

            /**
             * Determines if the value is a compile-
             * time constant or not. This is used
             * to enable constant folding and other
             * optimizations.
             */
            virtual bool isCompileConstant() const noexcept = 0;

            /**
             * Type-specific instructions.
             *
             * The return value of a given function
             * xxxInstr() must be OpCode::XXX_<type>,
             * meaning an unsigned integer type would
             * return OpCode::ADD_UINT in its addInstr()
             * function.
             *
             * If the given type doesn't allow for a
             * given operation, OpCode::NO_OP should
             * be returned instead.
             */
            virtual IR::OpCode addInstr() const noexcept = 0;
            virtual IR::OpCode subInstr() const noexcept = 0;
            virtual IR::OpCode mulInstr() const noexcept = 0;
            virtual IR::OpCode divInstr() const noexcept = 0;
            virtual IR::OpCode modInstr() const noexcept = 0;
            virtual IR::OpCode cmpInstr() const noexcept = 0;

            /**
             * Returns the "promotion level" of the type,
             * which is a numerical value used to determine
             * how type promotion should take place in the
             * event of an operation between two differing
             * types.
             *
             * For instance, in "3 + 2.3", if the first type
             * is 'int' with a promotion level of 2, and the
             * second type is 'float' with a promotion level
             * of 3, the resulting type will be 'float', since
             * 3 > 2. In the event that two different types have
             * the same priority, the resulting type is chosen
             * deterministically (either the type of the left value,
             * the type expected of the resulting expression, or
             * other, more /primitive/ methods).
             */
            virtual unsigned int promotionLevel() const noexcept = 0;

            /**
             * Returns a pointer to the
             * compile-time data of the
             * current value. If the current
             * value isn't a compile-time
             * constant, nullptr is returned
             * instead.
             *
             * The size of the data matches
             * the size returned by the
             * .size() function.
             *
             * This function doesn't add any
             * features to the language, but
             * is useful for optimizations.
             */
            virtual const std::uint8_t* constantValue() const noexcept = 0;

            /**
             * Sets the compile-time constant
             * value of the current type instance.
             * The given data must be at least
             * .size() bytes long.
             */
            virtual void setConstantValue(const std::uint8_t* data) noexcept = 0;

            /**
             * Type clone function to allow
             * for polymorphic type copying.
             *
             * Note:
             * This function isn't meant to
             * be used to copy values. It exists
             * to allow for abstract factories to
             * construct values of a type based
             * on a "template" value.
             */
            virtual std::unique_ptr<IBardlangType> clone() const = 0;
    };
};
