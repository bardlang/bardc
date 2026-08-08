/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Pointer Type class
*/

#pragma once

#include "../BaseNumericType.hpp"


namespace Bardlang::Compiling::Types {
    inline constexpr char _POINTER_TYPE_NAME[] = "pointer";

    class Pointer : public BaseNumericType<std::uintptr_t, _POINTER_TYPE_NAME> {
        std::unique_ptr<IType> m_PointsTo;
        std::string m_Name;

        public:
            Pointer(std::unique_ptr<IType>&& pointsTo);
            Pointer(const IType& pointsTo);

            const IType& pointsToType() const noexcept { return *m_PointsTo; }

            inline unsigned int promotionLevel() const noexcept override { return UINT64; }
            std::unique_ptr<IType> clone() const override;

            inline std::string_view name() const noexcept override { return m_Name; }

            std::unique_ptr<IType> emitDeref(DataPool& instructions) const override;

        private:
            inline InstructionType typeClass() const noexcept override { return InstructionType::UINT; }
    };
}
