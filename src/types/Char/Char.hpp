/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Char type
*/

#pragma once

#include "../BaseIntegralType/BaseIntegralType.hpp"


namespace Bardlang::Types {
    class Char : public BaseIntegralType {
        public:
            Char() noexcept;

            inline std::string_view name() const noexcept override { return "char"; }
            inline std::size_t size() const noexcept override      { return 1; }

            inline bool isSigned() const noexcept override { return false; }

            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Char>(); }
    };
}
