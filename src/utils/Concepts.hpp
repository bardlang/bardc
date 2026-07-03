/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Utility header file for
** some useful concepts
*/

#pragma once

#include <type_traits>


namespace Bardlang::Utils {
    template <typename T>
    concept NumberType = std::is_integral_v<T>;
}
