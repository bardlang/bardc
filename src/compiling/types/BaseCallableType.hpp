/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseCallableType class
*/

#pragma once

#include "ICallableType.hpp"


namespace Bardlang::Compiling::Types {
    /**
     * Utility base type to aid
     * implementation of callable
     * types.
     *
     * This could've been implemented
     * using virtual inheritance, but
     * in order to improve performance,
     * we avoid doing so.
     */
    class BaseCallableType : public ICallableType {
        public:
            BaseCallableType() = default;

            inline bool matches(const IType& other) const noexcept override { return name() == other.name(); }

            inline bool emitCast(const IType& toType, DataPool& instructions) const override { return false; }

            inline std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) const override { return nullptr; }
    };
}
