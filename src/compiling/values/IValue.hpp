/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IValue interface
*/

#pragma once

#include <ostream>


namespace Bardlang::Compiling::Values {
    class IValue {
        public:
            virtual ~IValue() = default;

            virtual void write(std::ostream& stream) const = 0;

            // Implement operator<() so a set
            // can be constructed
            virtual bool operator<(const IValue& other) const = 0;

            // To allow implementation of operator<()
            // across all value types
            virtual std::size_t hash() const = 0;
    };
}

template <>
struct std::hash<Bardlang::Compiling::Values::IValue> {
    inline std::size_t operator()(const Bardlang::Compiling::Values::IValue& val) const noexcept { return val.hash(); }
};
