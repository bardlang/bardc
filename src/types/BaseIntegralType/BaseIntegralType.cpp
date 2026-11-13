/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** BaseIntegralType abstract class
*/

#include "BaseIntegralType.hpp"


Bardlang::Types::BaseIntegralType::BaseIntegralType() noexcept
    : BaseNumericType()
{

}

auto Bardlang::Types::BaseIntegralType::supportsBinop(const IType& other) const -> std::unique_ptr<IType>
{
    const auto* otherIntegral = dynamic_cast<const BaseIntegralType*>(&other);
    if (!otherIntegral)
        return nullptr;

    return size() >= otherIntegral->size()
        ? clone()
        : otherIntegral->clone();
}

auto Bardlang::Types::BaseIntegralType::supportsNegate() const -> std::unique_ptr<IType>
{
    return isSigned()
        ? clone()
        : nullptr;
}
