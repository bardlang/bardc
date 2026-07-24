/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnsupportedOperationException class
*/

#pragma once

#include "../CompilerException/CompilerException.hpp"


namespace Bardlang::Exceptions {
    class UnsupportedOperationException : public CompilerException {
        static constexpr std::string_view ERROR_CODE = "BLEX31202";

        public:
            UnsupportedOperationException(Utils::SourceInfo source, std::string_view operation);
            UnsupportedOperationException(Utils::SourceInfo source, std::string_view operation, std::string_view type);
            UnsupportedOperationException(Utils::SourceInfo source, std::string_view operation, std::string_view typeA, std::string_view typeB);
    };
}
