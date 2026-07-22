/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Uint64 Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _UINT64_TYPE_NAME[] = "uint64";

    class Uint64 : public BaseNumericType<std::uint64_t, _UINT64_TYPE_NAME> {
        public:
            Uint64();

            inline unsigned int promotionLevel() const noexcept override { return UINT64; }
            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Uint64>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::UINT; }
    };
}
