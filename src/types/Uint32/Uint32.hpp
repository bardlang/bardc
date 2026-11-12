/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Uint32 type
*/

#pragma once

#include "../BaseIntegralType/BaseIntegralType.hpp"


namespace Bardlang::Types {
    class Uint32 : public BaseIntegralType {
        public:
            Uint32() noexcept;

            inline std::string_view name() const noexcept override { return "uint32"; }
            inline std::size_t size() const noexcept override      { return 4; }

            inline bool isSigned() const noexcept override { return false; }

            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Uint32>(); }
    };
}
