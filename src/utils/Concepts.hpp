/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Utility header file for
** some useful concepts
*/

#pragma once

#include <type_traits>
#include <variant>
#include <memory>


namespace Bardlang::Utils {
    template <typename T, typename V>
    struct is_variant_of : std::false_type {};

    template <typename T, typename... Vs>
    struct is_variant_of<T, std::variant<Vs...>> : std::bool_constant<(std::is_same<T, Vs>::value || ...)> {};

    template <typename T, typename V>
    inline constexpr bool is_variant_of_v = is_variant_of<T, V>::value;

    template <typename T, typename V>
    concept VariantOf = is_variant_of_v<T, V>;

    template <typename T>
    concept NumberType = std::is_integral_v<T> || std::is_floating_point_v<T> || std::is_enum_v<T>;

    template <typename T>
    concept Serializable = std::is_standard_layout_v<T> && std::is_trivial_v<T>;

    template <typename T, typename P = std::unique_ptr<T>>
    concept Clonable = requires (const T& templ)
    {
        { templ.clone() } -> std::same_as<P>;
    };

    /**
     *    !!!  VERY IMPORTANT  !!!
     * This concept assumes the string
     * returned by `.name()` is a literal
     * constant string for optimization.
     *
     * If this isn't the case, undefined
     * behaviour will inevitably occur.
     */
    template <typename T>
    concept Named = requires (const T& value)
    {
        { value.name() } -> std::convertible_to<std::string_view>;
    };

    template <typename T, typename P = std::unique_ptr<T>>
    concept NamedClonable = Named<T> && Clonable<T, P>;
}
