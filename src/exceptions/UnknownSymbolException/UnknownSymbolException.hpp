/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnknownSymbolException class
*/

#pragma once

#include "../CompilerException/CompilerException.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class UnknownSymbolException : public CompilerException {
        static constexpr std::string_view ERROR_CODE = "BLEX31101";

        public:
            UnknownSymbolException(const Lexing::Token& symbol);
    };
}
