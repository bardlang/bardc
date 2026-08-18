/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseType abstract class
*/

#pragma once

#include "IType.hpp"
#include <typeinfo>


namespace Bardlang::Types {
    class BaseType : public IType {
        public:
            constexpr BaseType() noexcept = default;

            // Utils
            inline bool isEqual(const IType& other) const noexcept override { return typeid(*this) == typeid(other); }
            inline bool isEquivalent(const IType& other) const noexcept override { return isEqual(other); }
            inline bool canConvertTo(const IType& other) const noexcept override { return false; }

            // Binary operations
            inline const IType* supportsAdd(const IType& other) const noexcept override { return nullptr; };
            inline const IType* supportsSub(const IType& other) const noexcept override { return nullptr; };
            inline const IType* supportsMul(const IType& other) const noexcept override { return nullptr; };
            inline const IType* supportsDiv(const IType& other) const noexcept override { return nullptr; };
            inline const IType* supportsMod(const IType& other) const noexcept override { return nullptr; };

            // Unary operations
            inline const IType* supportsDeref() const noexcept override { return nullptr; }
            inline const IType* supportsUnaryPlus() const noexcept override { return nullptr; }
            inline const IType* supportsNegate() const noexcept override { return nullptr; }

            // Misc. operations
            inline const IType* supportsInvoke() const noexcept override { return nullptr; }
            inline std::span<const std::unique_ptr<IType>> invokeParams() const noexcept override { return {}; }
    };
}
