/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Float32 type
*/

#pragma once

#include "../BaseFloatingPointType/BaseFloatingPointType.hpp"


namespace Bardlang::Types {
    class Float32 : public BaseFloatingPointType {
        public:
            Float32() noexcept;

            inline std::string_view name() const noexcept override { return "float32"; }
            inline std::size_t size() const noexcept override      { return 4; }
            inline std::unique_ptr<IType> clone() const override   { return std::make_unique<Float32>(); }
    };
}
