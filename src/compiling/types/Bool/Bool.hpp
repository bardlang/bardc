/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Bool Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _BOOL_TYPE_NAME[] = "bool";

    class Bool : public BaseNumericType<bool, _BOOL_TYPE_NAME> {
        public:
            Bool();

            inline unsigned int promotionLevel() const noexcept override { return CHAR; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Bool>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::UINT; }
    };
}
