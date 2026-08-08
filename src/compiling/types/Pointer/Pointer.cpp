/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Pointer Type class
*/

#include "Pointer.hpp"


Bardlang::Compiling::Types::Pointer::Pointer(std::unique_ptr<IType>&& pointsTo)
    : BaseNumericType()
    , m_PointsTo(std::move(pointsTo))
    , m_Name(m_PointsTo->name())
{
    m_Name += '*';
}

Bardlang::Compiling::Types::Pointer::Pointer(const IType& pointsTo)
    : BaseNumericType()
    , m_PointsTo(pointsTo.clone())
    , m_Name(m_PointsTo->name())
{
    m_Name += '*';
}

auto Bardlang::Compiling::Types::Pointer::emitDeref(DataPool& instructions) const -> std::unique_ptr<IType>
{
    if (m_PointsTo->size() <= UINT16_MAX) {
        instructions.emit(IR::OpCode::LOADADDR);
        instructions.emit<std::uint16_t>(m_PointsTo->size());
    } else {
        instructions.emit(IR::OpCode::LOADADDR_LONG);
        instructions.emit<std::uint32_t>(m_PointsTo->size());
    }

    return m_PointsTo->clone();
}

auto Bardlang::Compiling::Types::Pointer::clone() const -> std::unique_ptr<IType>
{
    return std::make_unique<Pointer>(*m_PointsTo);
}
