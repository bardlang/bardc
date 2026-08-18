/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IType interface
*/

#pragma once

#include <string_view>


namespace Bardlang::Types {
    class IType {
        public:
            virtual ~IType() = default;

            /**
             * Retrieves the name of the type, i.e.
             * the identifier used to reference the
             * type in code.
             */
            virtual std::string_view name() const noexcept = 0;

            /**
             * Determines if the type is exactly
             * equal to the other type. An alias
             * compared to what it resolves to
             * would yield false.
             */
            virtual bool isEqual(const IType& other) const noexcept = 0;

            /**
             * Determines if the type is equivalent
             * to the other type. An alias compared
             * to what it resolves to would yield
             * true.
             */
            virtual bool isEquivalent(const IType& other) const noexcept = 0;

            /**
             * Determines if the type can be converted
             * into the other type.
             */
            virtual bool canConvertTo(const IType& other) const noexcept = 0;

            /* ------------ Binary operation support ------------ */

            /**
             * Returns the type that results from
             * the sum between the current type and
             * the other type.
             * If the two types can't be added,
             * nullptr is returned instead.
             */
            virtual const IType* supportsAdd(const IType& other) const noexcept = 0;

            /**
             * Returns the type that results from
             * the difference between the current
             * type and the other type.
             * If the two types can't be subtracted,
             * nullptr is returned instead.
             */
            virtual const IType* supportsSub(const IType& other) const noexcept = 0;

            /**
             * Returns the type that results from
             * the product between the current
             * type and the other type.
             * If the two types can't be multiplied,
             * nullptr is returned instead.
             */
            virtual const IType* supportsMul(const IType& other) const noexcept = 0;

            /**
             * Returns the type that results from
             * the quotient between the current
             * type and the other type.
             * If the two types can't be divided,
             * nullptr is returned instead.
             */
            virtual const IType* supportsDiv(const IType& other) const noexcept = 0;

            /**
             * Returns the type that results from
             * the modulo between the current
             * type and the other type.
             * If the modulo of the two types can't
             * be taken, nullptr is returned instead.
             */
            virtual const IType* supportsMod(const IType& other) const noexcept = 0;

            /* ------------- Unary operation support ------------ */

            /**
             * Returns the type that results from
             * dereferencing the current type.
             *
             * Returns nullptr if the type can't
             * be dereferenced.
             */
            virtual const IType* supportsDeref() const noexcept = 0;

            /**
             * Returns the type that results from
             * the unary plus operation on the
             * current type.
             *
             * Returns nullptr if the type doesn't
             * support the unary plus operation.
             */
            virtual const IType* supportsUnaryPlus() const noexcept = 0;

            /**
             * Returns the type that results from
             * negating the current type (unary -).
             *
             * Returns nullptr if the type doesn't
             * support negation.
             */
            virtual const IType* supportsNegate() const noexcept = 0;
    };

    /**
     * Retrieves the common type
     * the two types, if any.
     */
    inline IType* commonType(IType& a, IType& b)
    {
        if (a.canConvertTo(b))
            return &b;

        if (b.canConvertTo(a))
            return &a;

        return nullptr;
    }
}
