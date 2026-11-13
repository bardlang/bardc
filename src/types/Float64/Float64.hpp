/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Float64 type
*/

#pragma once

#include "../BaseFloatingPointType/BaseFloatingPointType.hpp"


namespace Bardlang::Types {
    class Float64 : public BaseFloatingPointType {
        public:
            Float64() noexcept;

            inline std::string_view name() const noexcept override { return "float64"; }
            inline std::size_t size() const noexcept override      { return 8; }
            inline std::unique_ptr<IType> clone() const override   { return std::make_unique<Float64>(); }
    };
}
