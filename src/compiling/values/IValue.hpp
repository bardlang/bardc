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
    };
}
