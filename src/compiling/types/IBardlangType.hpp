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


namespace Bardlang::Compiling {
    class IBardlangType {
        public:
            virtual ~IBardlangType() = default;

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
             */
            virtual const std::uint8_t* constantValue() const noexcept = 0;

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
    };
};
