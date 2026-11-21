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
            inline bool isEqual(const IType& other) const noexcept override                   { return typeid(*this) == typeid(other); }
            inline bool isEquivalent(const IType& other) const noexcept override              { return isEqual(other); }
            inline bool isConvertibleTo(const IType& other) const noexcept override           { return isEquivalent(other); }
            inline bool isImplicitlyConvertibleTo(const IType& other) const noexcept override { return false; }

            // Binary operations
            inline std::unique_ptr<IType> supportsAdd(const IType& other) const override { return nullptr; };
            inline std::unique_ptr<IType> supportsSub(const IType& other) const override { return nullptr; };
            inline std::unique_ptr<IType> supportsMul(const IType& other) const override { return nullptr; };
            inline std::unique_ptr<IType> supportsDiv(const IType& other) const override { return nullptr; };
            inline std::unique_ptr<IType> supportsMod(const IType& other) const override { return nullptr; };

            // Unary operations
            inline std::unique_ptr<IType> supportsDeref() const override     { return nullptr; }
            inline std::unique_ptr<IType> supportsUnaryPlus() const override { return nullptr; }
            inline std::unique_ptr<IType> supportsNegate() const override    { return nullptr; }

            // Misc. operations
            inline std::unique_ptr<IType> supportsInvoke() const override                { return nullptr; }
            inline std::span<const std::unique_ptr<IType>> invokeParams() const override { return {}; }
    };
}
