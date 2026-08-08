/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** LValue Type class
*/

#pragma once

#include "../IType.hpp"


namespace Bardlang::Compiling::Types {
    class LValue : public IType {
        std::unique_ptr<IType> m_BaseType;
        std::size_t m_VariableID;

        public:
            LValue(std::unique_ptr<IType>&& type, std::size_t variableId);

            inline std::size_t variable() const noexcept { return m_VariableID; }
            inline const IType& base() const noexcept { return *m_BaseType; }

            inline std::string_view name() const noexcept override { return m_BaseType->name(); }
            inline std::size_t size() const noexcept override { return m_BaseType->size(); }
            inline bool matches(const IType& other) const noexcept override { return m_BaseType->matches(other); }

            // constexpr variables not supported yet
            inline bool isCompileConstant() const noexcept override { return false; };
            inline const std::uint8_t* constantValue() const noexcept override { return nullptr; };

            inline std::unique_ptr<IType> emitInvoke(std::span<const Parsing::Nodes::NodePtr> args, NodePushFnc pushArg, DataPool& instructions) const override { return m_BaseType->emitInvoke(args, pushArg, instructions); }
            inline bool emitCast(const IType& toType, DataPool& instructions) const override { return m_BaseType->emitCast(toType, instructions); };

            inline std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) const override { return m_BaseType->emitAdd(other, instructions); }
            inline std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) const override { return m_BaseType->emitSub(other, instructions); }
            inline std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) const override { return m_BaseType->emitMul(other, instructions); }
            inline std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) const override { return m_BaseType->emitDiv(other, instructions); }
            inline std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) const override { return m_BaseType->emitMod(other, instructions); }

            inline std::unique_ptr<IType> emitDeref(DataPool& instructions) const override { return m_BaseType->emitDeref(instructions); }

            std::unique_ptr<IType> clone() const override;
    };
}
