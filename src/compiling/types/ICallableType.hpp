/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ICallableType interface
*/

#pragma once

#include "IType.hpp"


namespace Bardlang::Compiling {
    /**
     * Interface for all callable
     * types available in Bardlang.
     */
    class ICallableType : public IType {
        public:
            /**
             * Retrieves the types of the
             * parameters required to invoke
             * the type (in order).
             * The parameter types should only
             * be used to cast compatible types
             * to their expected counterparts,
             * or to ensure the types of the given
             * arguments match the parameter types.
             */
            virtual std::span<const std::unique_ptr<IType>> params() const = 0;

            /**
             * Retrieves the type of the
             * value returned by the function.
             */
            virtual const IType& returnType() const = 0;
    };
}
