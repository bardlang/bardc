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

            inline std::unique_ptr<IType> emitInvoke(std::span<const Parsing::Nodes::NodePtr> args, NodePushFnc pushArg, DataPool& instructions) const noexcept override { return nullptr; }
            inline std::unique_ptr<IType> emitCast(const IType& toType, DataPool& instructions) const noexcept override { return nullptr; }

            inline std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) const noexcept override { return nullptr; }
            inline std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) const noexcept override { return nullptr; }
            inline std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) const noexcept override { return nullptr; }
            inline std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) const noexcept override { return nullptr; }
            inline std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) const noexcept override { return nullptr; }
    };
}
