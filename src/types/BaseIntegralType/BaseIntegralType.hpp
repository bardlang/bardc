/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseIntegralType abstract class
*/

#pragma once

#include "../BaseNumericType/BaseNumericType.hpp"


namespace Bardlang::Types {
    class BaseIntegralType : public BaseNumericType {
        public:
            BaseIntegralType() noexcept;

            /**
             * Determines if the integral
             * type is signed or not.
             */
            virtual bool isSigned() const noexcept = 0;

            // Binary operations
            std::unique_ptr<IType> supportsAdd(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsSub(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsMul(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsDiv(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsMod(const IType& other) const override { return supportsBinop(other); }

            // Unary operations
            std::unique_ptr<IType> supportsNegate() const override;

        private:
            std::unique_ptr<IType> supportsBinop(const IType& other) const;
    };
}
