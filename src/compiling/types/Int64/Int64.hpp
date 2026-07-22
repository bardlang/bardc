/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Int64 Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _INT64_TYPE_NAME[] = "int64";

    class Int64 : public BaseNumericType<std::int64_t, _INT64_TYPE_NAME> {
        public:
            Int64();

            inline unsigned int promotionLevel() const noexcept override { return INT64; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Int64>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::INT; }
    };
}
