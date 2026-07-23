/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Void Type class
*/

#pragma once

#include "../BaseType.hpp"


namespace Bardlang::Compiling::Types {
    class Void : public BaseType {
        public:
            Void() noexcept;

            inline std::string_view name() const noexcept { return "void"; }
            inline std::size_t size() const noexcept { return 0; }

            inline bool isCompileConstant() const noexcept { return false; }
            inline const std::uint8_t* constantValue() const noexcept { return nullptr; }

            inline std::unique_ptr<IType> clone() const { return std::make_unique<Void>(); }
    };
}
