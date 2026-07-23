/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnsupportedConversionException class
*/

#pragma once

#include "../CompilerException/CompilerException.hpp"


namespace Bardlang::Exceptions {
    class UnsupportedConversionException : public CompilerException {
        static constexpr std::string_view ERROR_CODE = "BLEX31203";

        public:
            UnsupportedConversionException(Utils::SourceInfo source, std::string_view from, std::string_view to);
    };
}
