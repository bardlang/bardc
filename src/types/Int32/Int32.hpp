/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Int32 type
*/

#pragma once

#include "../BaseIntegralType/BaseIntegralType.hpp"


namespace Bardlang::Types {
    class Int32 : public BaseIntegralType {
        public:
            Int32() noexcept;

            inline std::string_view name() const noexcept override { return "int32"; }
            inline std::size_t size() const noexcept override      { return 4; }

            inline bool isSigned() const noexcept override { return true; }

            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Int32>(); }
    };
}
