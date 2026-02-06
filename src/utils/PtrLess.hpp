/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** PtrLess
*/

#pragma once

#include <memory>


namespace Bardlang::Utils {
    template <typename T>
    class PtrLess {
        using pointer = std::unique_ptr<T>;

        public:
            PtrLess() = default;

            bool operator()(const pointer& lhs, const pointer& rhs) const
            {
                if (!lhs) return true;
                if (!rhs) return false;

                return *lhs < *rhs;
            }
    };
}
