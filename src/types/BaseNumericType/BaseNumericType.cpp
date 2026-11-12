/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** BaseNumericType abstract class
*/

#include "BaseNumericType.hpp"
#include <Bardlang/types.hpp>


Bardlang::Types::BaseNumericType::BaseNumericType() noexcept
{

}

bool Bardlang::Types::BaseNumericType::isConvertibleTo(const IType& other) const noexcept
{
    if (isEquivalent(other))
        return true;

    // all numeric types are convertible into one another
    return dynamic_cast<const BaseNumericType*>(&other) != nullptr;
}

bool Bardlang::Types::BaseNumericType::isImplicitlyConvertibleTo(const IType& other) const noexcept
{
    if (isEquivalent(other))
        return true;

    if (!dynamic_cast<const BaseNumericType*>(&other))
        return false;

    // conversion to a smaller size
    // is not implicit
    if (size() > other.size())
        return false;

    // always possible
    if (size() < other.size())
        return true;

    const auto* thisIntegral  = dynamic_cast<const BaseIntegralType*>(this);
    const auto* otherIntegral = dynamic_cast<const BaseIntegralType*>(&other);

    // both float, so possible (they are equivalent)
    if (!thisIntegral && !otherIntegral)
        return true;

    // both integral types of same
    // size, so conversion is only
    // possible if converting to
    // a signed type.
    if (thisIntegral == otherIntegral)
        return otherIntegral->isSigned();

    // floating-point to integral is not possible
    // if both have the same size (the other way
    // around works, i.e. integral is implicitly
    // convertible to float of same size)
    return !thisIntegral;
}
