/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IllegalWriteException class
*/

#pragma once

#include "../CompilerException/CompilerException.hpp"


namespace Bardlang::Exceptions {
    class IllegalWriteException : public CompilerException {
        static constexpr std::string_view ERROR_CODE = "BLEX31103";

        public:
            IllegalWriteException(Utils::SourceInfo source);
    };
}
