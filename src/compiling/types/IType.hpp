/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IType interface
*/

#pragma once

#include <Bardlang/parsing.hpp>
#include <IR/bytecode.hpp>
#include <string_view>
#include <functional>
#include <memory>
#include <span>


namespace Bardlang::Compiling {
    class DataPool;
    class Visitor;

    /**
     * Interface for all types
     * available in Bardlang.
     */
    class IType {
        public:
            using NodePushFnc = std::function<std::unique_ptr<IType>(const std::unique_ptr<Parsing::Nodes::Node>&)>;

        public:
            virtual ~IType() = default;

            /**
             * Display name for the type, which
             * will be shown in compile-time
             * messages (usually warnings and
             * errors).
             */
            virtual std::string_view name() const noexcept = 0;

            /**
             * The size, in bytes, of the type.
             */
            virtual std::size_t size() const noexcept = 0;

            /**
             * Determines if the current type
             * matches (i.e. is the same as) the
             * other type.
             */
            virtual bool matches(const IType& other) const noexcept = 0;

            /**
             * Determines if the value is a compile-
             * time constant or not. This is used
             * to enable constant folding and other
             * optimizations.
             */
            virtual bool isCompileConstant() const noexcept = 0;

            /**
             * Returns a pointer to the
             * compile-time data of the
             * current value. If the current
             * value isn't a compile-time
             * constant, nullptr is returned
             * instead.
             *
             * The size of the data matches
             * the size returned by the
             * .size() function.
             *
             * This function doesn't add any
             * features to the language, but
             * is useful for optimizations.
             */
            virtual const std::uint8_t* constantValue() const noexcept = 0;

            /**
             * Type-specific operations
             *
             * The following functions are used
             * to emit the necessary instructions
             * to produce a given operation.
             *
             * The type resulting from the operation
             * is then returned as a value.
             *
             * If the type doesn't support the given
             * operation, a nullptr is returned instead.
             */
            virtual std::unique_ptr<IType> emitInvoke(std::span<const std::unique_ptr<Parsing::Nodes::Node>> args, NodePushFnc pushArg, DataPool& instructions) const = 0;
            virtual bool emitCast(const IType& toType, DataPool& instructions) const = 0;

            virtual std::unique_ptr<IType> emitAdd(const IType& other, DataPool& instructions) const = 0;
            virtual std::unique_ptr<IType> emitSub(const IType& other, DataPool& instructions) const = 0;
            virtual std::unique_ptr<IType> emitMul(const IType& other, DataPool& instructions) const = 0;
            virtual std::unique_ptr<IType> emitDiv(const IType& other, DataPool& instructions) const = 0;
            virtual std::unique_ptr<IType> emitMod(const IType& other, DataPool& instructions) const = 0;

            virtual std::unique_ptr<IType> emitDeref(DataPool& instructions) const = 0;

            /**
             * Type clone function to allow
             * for polymorphic type copying.
             */
            virtual std::unique_ptr<IType> clone() const = 0;
    };
};
