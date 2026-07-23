/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Uint32 Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _UINT32_TYPE_NAME[] = "uint32";

    class Uint32 : public BaseNumericType<std::uint32_t, _UINT32_TYPE_NAME> {
        public:
            Uint32();

            inline unsigned int promotionLevel() const noexcept override { return UINT32; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Uint32>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::UINT; }
    };
}
