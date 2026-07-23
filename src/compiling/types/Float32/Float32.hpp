/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Float32 Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _FLOAT32_TYPE_NAME[] = "float32";

    class Float32 : public BaseNumericType<float, _FLOAT32_TYPE_NAME> {
        public:
            Float32();

            inline unsigned int promotionLevel() const noexcept override { return FLOAT32; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Float32>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::FLOAT; }
    };
}
