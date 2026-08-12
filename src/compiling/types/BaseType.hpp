/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseType class
*/

#pragma once

#include "IType.hpp"


namespace Bardlang::Compiling::Types {
    /**
     * Utility base type to aid
     * implementation of Bardlang
     * types.
     */
    class BaseType : public IType {
        public:
            BaseType() = default;

            inline bool matches(const IType& other) const noexcept override { return name() == other.name(); }

            inline std::unique_ptr<IType> emitInvoke(std::span<const std::unique_ptr<Parsing::Nodes::Node>> args, NodePushFnc pushArg, DataPool& instructions) const override { return nullptr; }
            inline bool emitCast(const IType& toType, DataPool& instructions) const override { return false; }

            inline std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) const override { return nullptr; }
            inline std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) const override { return nullptr; }

            inline std::unique_ptr<IType> emitDeref(DataPool& instructions) const override { return nullptr; }
    };
}
