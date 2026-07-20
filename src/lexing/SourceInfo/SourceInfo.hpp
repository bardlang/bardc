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
}

namespace Bardlang::Lexing {
    struct SourceInfo {
        std::size_t index;
        std::size_t length;

        inline void printError(Utils::SourceFile& source, std::ostream& output = std::cerr)   const { return prettyPrint(source, output, "\033[1;31m"); }
        inline void printWarning(Utils::SourceFile& source, std::ostream& output = std::cerr) const { return prettyPrint(source, output, "\033[1;35m"); }

        void prettyPrint(Utils::SourceFile& source, std::ostream& output, std::string_view colorSequence) const;
    };
}
