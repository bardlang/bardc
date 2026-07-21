/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IType interface
*/

#pragma once

#include <IR/bytecode.hpp>
#include <string_view>
#include <memory>


namespace Bardlang::Compiling {
    class DataPool;

    class IType {
        public:
            virtual ~IType() = default;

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
             * Determines whether the type is
             * allowed to generate invoke operations
             * to be emitted or not.
             */
            virtual bool isCallable() const noexcept = 0;

            /**
             * Determines if the value is a compile-
             * time constant or not. This is used
             * to enable constant folding and other
             * optimizations.
             */
            virtual bool isCompileConstant() const noexcept = 0;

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
             * Type-specific operations
             *
             * The following functions are used
             * to emit the necessary instructions
             * to produce a given operation.
             *
             * The type resulting from the operation
             * is then returned as a value.
             *
             * If the type doesn't support the given
             * operation, a nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> emitAdd(IType& other, DataPool& instructions) noexcept = 0;
            virtual std::unique_ptr<IType> emitSub(IType& other, DataPool& instructions) noexcept = 0;
            virtual std::unique_ptr<IType> emitMul(IType& other, DataPool& instructions) noexcept = 0;
            virtual std::unique_ptr<IType> emitDiv(IType& other, DataPool& instructions) noexcept = 0;
            virtual std::unique_ptr<IType> emitMod(IType& other, DataPool& instructions) noexcept = 0;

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
             *
             * FIXME: rework
             */
            virtual unsigned int promotionLevel() const noexcept = 0;

            /**
             * Type clone function to allow
             * for polymorphic type copying.
             */
            virtual std::unique_ptr<IType> clone() const = 0;
    };
};
