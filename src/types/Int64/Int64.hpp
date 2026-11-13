/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Int64 type
*/

#pragma once

#include "../BaseIntegralType/BaseIntegralType.hpp"


namespace Bardlang::Types {
    class Int64 : public BaseIntegralType {
        public:
            Int64() noexcept;

            inline std::string_view name() const noexcept override { return "int64"; }
            inline std::size_t size() const noexcept override      { return 8; }

            inline bool isSigned() const noexcept override { return true; }

            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Int64>(); }
    };
}
