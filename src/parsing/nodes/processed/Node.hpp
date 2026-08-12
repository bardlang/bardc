/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Processed Node variant
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <variant>


namespace Bardlang::Parsing::Nodes::inline Processed {
    struct Float32Literal;
    struct FloatCast;
    struct IntCast;
    struct UintCast;

    using Node = std::variant<FloatCast,
                              IntCast,
                              UintCast>;
}

namespace Bardlang::Parsing::Nodes {
    template<Utils::VariantOf<Processed::Node> T, typename... Args>
    inline std::unique_ptr<Processed::Node> makeNodePtr(Args&&... args)
    {
        return std::make_unique<Processed::Node>(T(std::forward<Args>(args)...));
    }
}
