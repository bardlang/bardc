/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Bool Type class
*/

#pragma once

#include "../BaseType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _BOOL_TYPE_NAME[] = "bool";

    class Bool : public BaseType<bool, _BOOL_TYPE_NAME> {
        public:
            Bool();

            inline unsigned int promotionLevel() const noexcept override { return 0; }
            inline std::unique_ptr<IBardlangType> clone() const override { return std::make_unique<Bool>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return UINT; }
    };
}
