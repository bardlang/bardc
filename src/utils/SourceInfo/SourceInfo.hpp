/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** SourceInfo struct
*/

#pragma once

#include <string_view>
#include <iostream>
#include <cstdint>


namespace Bardlang::Utils {
    class SourceFile;

    struct SourceInfo {
        std::size_t index;
        std::size_t length;

        inline SourceInfo operator+(const SourceInfo& other) const { return SourceInfo(*this) += other; }
        SourceInfo& operator+=(const SourceInfo& other);

        inline void printError(SourceFile& source, std::ostream& output = std::cerr)   const { return prettyPrint(source, output, "\033[1;31m"); }
        inline void printWarning(SourceFile& source, std::ostream& output = std::cerr) const { return prettyPrint(source, output, "\033[1;35m"); }

        void prettyPrint(SourceFile& source, std::ostream& output, std::string_view colorSequence) const;
    };
}
