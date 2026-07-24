/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnknownTypeException class
*/

#pragma once

#include "../CompilerException/CompilerException.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class UnknownTypeException : public CompilerException {
        static constexpr std::string_view ERROR_CODE = "BLEX31201";

        public:
            UnknownTypeException(const Lexing::Token& symbol);
    };
}
