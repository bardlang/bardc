/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Char Type class
*/

#pragma once

#include "../BaseType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _CHAR_TYPE_NAME[] = "char";

    class Char : public BaseType<std::uint8_t, _CHAR_TYPE_NAME> {
        public:
            Char();

            inline unsigned int promotionLevel() const noexcept override { return 1; }
            inline std::unique_ptr<IBardlangType> clone() const override { return std::make_unique<Char>(); }

        private:
            inline InstructionType typeClass() const noexcept override { return UINT; }
    };
}
