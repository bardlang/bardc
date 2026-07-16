/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UnknownTypeException
*/

#pragma once

#include "../BaseException/BaseException.hpp"


namespace Bardlang::Lexing {
    class Token;
}

namespace Bardlang::Exceptions {
    class UnknownTypeException : public BaseException {
        public:
            UnknownTypeException(const Lexing::Token& type);

        private:
            static std::string generateMessage(const Lexing::Token& type);
    };
}
