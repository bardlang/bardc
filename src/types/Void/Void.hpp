/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Void type
*/

#pragma once

#include "../BaseType.hpp"


namespace Bardlang::Types {
    class Void : public BaseType {
        public:
            Void() noexcept;

            inline std::string_view name() const noexcept override { return "void"; }
            inline std::size_t size() const noexcept override      { return 0; }
            inline std::unique_ptr<IType> clone() const override   { return std::make_unique<Void>(); }
    };
}
