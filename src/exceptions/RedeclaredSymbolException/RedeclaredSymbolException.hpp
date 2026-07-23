/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** RedeclaredSymbolException class
*/

#pragma once

#include "../CompilerException/CompilerException.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class RedeclaredSymbolException : public CompilerException {
        static constexpr std::string_view ERROR_CODE = "BLEX31102";

        public:
            RedeclaredSymbolException(const Lexing::Token& symbol);
    };
}
