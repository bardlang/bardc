/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Int32 Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _INT32_TYPE_NAME[] = "int32";

    class Int32 : public BaseNumericType<std::int32_t, _INT32_TYPE_NAME> {
        public:
            Int32();

            inline unsigned int promotionLevel() const noexcept override { return INT32; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Int32>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::INT; }
    };
}
