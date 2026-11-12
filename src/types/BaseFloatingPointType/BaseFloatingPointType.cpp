/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** BaseFloatingPointType abstract class
*/

#include "BaseFloatingPointType.hpp"


Bardlang::Types::BaseFloatingPointType::BaseFloatingPointType() noexcept
    : BaseNumericType()
{

}

auto Bardlang::Types::BaseFloatingPointType::supportsBinop(const IType& other) const -> std::unique_ptr<IType>
{
    const auto* otherFloat = dynamic_cast<const BaseFloatingPointType*>(&other);
    if (!otherFloat)
        return nullptr;

    return size() >= otherFloat->size()
        ? clone()
        : otherFloat->clone();
}
