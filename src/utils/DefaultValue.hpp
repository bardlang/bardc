/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** DefaultValue utility
*/

#pragma once


namespace Bardlang::Utils {
    template <typename T>
    concept DefaultValueProvider = requires { { T::get() }; };

    template <typename T>
    struct DefaultValue { static constexpr T get() { return T{}; } };

    template <>
    struct DefaultValue<void> { static constexpr void get() { return; } };

    template <typename T, typename E>
    struct ThrowDefaultValue { [[noreturn]] static constexpr T get() { throw E(); } };
}
