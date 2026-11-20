/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Pointer type
*/

#pragma once

#include "../BaseIntegralType/BaseIntegralType.hpp"


namespace Bardlang::Types {
    class Pointer : public BaseIntegralType {
        std::unique_ptr<IType> m_BaseType;
        std::string m_Name;

        public:
            Pointer(std::unique_ptr<IType>&& base);

            inline std::string_view name() const noexcept override { return m_Name; }
            inline std::size_t size() const noexcept override      { return 8; }

            inline bool isSigned() const noexcept override { return false; }

            inline std::unique_ptr<IType> supportsDeref() const override { return m_BaseType->clone(); }

            inline std::unique_ptr<IType> clone() const override { return std::make_unique<Pointer>(m_BaseType->clone()); }
    };
}
