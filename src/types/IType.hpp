/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IType interface
*/

#pragma once

#include <string_view>
#include <memory>
#include <span>


namespace Bardlang::Types {
    class IType {
        public:
            virtual ~IType() = default;

            /**
             * A unique name for the type.
             *
             * The main purpose of this name is to
             * make error reporting and debugging
             * easier.
             */
            virtual std::string_view name() const noexcept = 0;

            /**
             * Determines the size (in bytes) of
             * the Bardlang type being described
             * (not the C++ type).
             */
            virtual std::size_t size() const noexcept = 0;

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
            virtual bool isConvertibleTo(const IType& other) const noexcept = 0;

            /**
             * Determines if the type can be
             * implicitly converted to another
             * type. If true, isConvertibleTo()
             * is implied (and assumed) to also
             * be true.
             */
            virtual bool isImplicitlyConvertibleTo(const IType& other) const noexcept = 0;

            /* ------------ Binary operation support ------------ */

            /**
             * Returns the type that results from
             * the sum between the current type and
             * the other type.
             * If the two types can't be added,
             * nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> supportsAdd(const IType& other) const = 0;

            /**
             * Returns the type that results from
             * the difference between the current
             * type and the other type.
             * If the two types can't be subtracted,
             * nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> supportsSub(const IType& other) const = 0;

            /**
             * Returns the type that results from
             * the product between the current
             * type and the other type.
             * If the two types can't be multiplied,
             * nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> supportsMul(const IType& other) const = 0;

            /**
             * Returns the type that results from
             * the quotient between the current
             * type and the other type.
             * If the two types can't be divided,
             * nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> supportsDiv(const IType& other) const = 0;

            /**
             * Returns the type that results from
             * the modulo between the current
             * type and the other type.
             * If the modulo of the two types can't
             * be taken, nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> supportsMod(const IType& other) const = 0;

            /* ------------- Unary operation support ------------ */

            /**
             * Returns the type that results from
             * dereferencing the current type.
             *
             * Returns nullptr if the type can't
             * be dereferenced.
             */
            virtual std::unique_ptr<IType> supportsDeref() const = 0;

            /**
             * Returns the type that results from
             * the unary plus operation on the
             * current type.
             *
             * Returns nullptr if the type doesn't
             * support the unary plus operation.
             */
            virtual std::unique_ptr<IType> supportsUnaryPlus() const = 0;

            /**
             * Returns the type that results from
             * negating the current type (unary -).
             *
             * Returns nullptr if the type doesn't
             * support negation.
             */
            virtual std::unique_ptr<IType> supportsNegate() const = 0;

            /* ---------------- Misc. operations ---------------- */

            /**
             * Determines if the type is invocable,
             * and if so, what calling the type yields.
             *
             * Returns nullptr if the type can't be invoked.
             */
            virtual std::unique_ptr<IType> supportsInvoke() const = 0;

            /**
             * Returns the parameter types required
             * to invoke the type.
             *
             * If the type isn't invocable, an empty
             * span is returned.
             *
             * Note:
             * This function can't be used to determine
             * if a type is invocable or not, as an
             * invocable type may require no parameters,
             * meaning it will return an empty span
             * despite being invocable.
             */
            virtual std::span<const std::unique_ptr<IType>> invokeParams() const = 0;

            /* ----------------- Implementation ----------------- */

            virtual std::unique_ptr<IType> clone() const = 0;
    };
}
