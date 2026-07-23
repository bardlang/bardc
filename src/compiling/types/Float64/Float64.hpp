/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Float64 Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _FLOAT64_TYPE_NAME[] = "float64";

    class Float64 : public BaseNumericType<double, _FLOAT64_TYPE_NAME> {
        public:
            Float64();

            inline unsigned int promotionLevel() const noexcept override { return FLOAT64; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Float64>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::FLOAT; }
    };
}
