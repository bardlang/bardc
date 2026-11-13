/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseNumericType abstract class
*/

#pragma once

#include "../BaseType.hpp"


namespace Bardlang::Types {
    /**
     * Abstract class for all
     * numeric types.
     *
     * Note:
     * Operations aren't implemented
     * here, since integral types
     * can't get added to floating-
     * point types without conversion
     * of one to the other.
     * This doesn't mean the language
     * doesn't support adding a float
     * to an int, since when doing an
     * addition, if the operation isn't
     * natively supported, a conversion
     * is attempted, and if successful,
     * the operation is attempted with
     * the converted type. This allows
     * adding floats to integral types.
     */
    class BaseNumericType : public BaseType {
        public:
            BaseNumericType() noexcept;

            // Conversions
            bool isConvertibleTo(const IType& other) const noexcept override;
            bool isImplicitlyConvertibleTo(const IType& other) const noexcept override;

            // Unary operations
            inline std::unique_ptr<IType> supportsUnaryPlus() const override { return clone(); };
            inline std::unique_ptr<IType> supportsNegate() const override    { return clone(); };
    };
}
