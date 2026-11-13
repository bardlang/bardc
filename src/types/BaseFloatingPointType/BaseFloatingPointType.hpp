/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseFloatingPointType abstract class
*/

#pragma once

#include "../BaseNumericType/BaseNumericType.hpp"


namespace Bardlang::Types {
    class BaseFloatingPointType : public BaseNumericType {
        public:
            BaseFloatingPointType() noexcept;

            std::unique_ptr<IType> supportsAdd(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsSub(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsMul(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsDiv(const IType& other) const override { return supportsBinop(other); }
            std::unique_ptr<IType> supportsMod(const IType& other) const override { return supportsBinop(other); }

        private:
            std::unique_ptr<IType> supportsBinop(const IType& other) const;

    };
}
