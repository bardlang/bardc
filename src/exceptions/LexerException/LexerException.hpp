/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** LexerException
*/

#pragma once

#include "../BaseException/BaseException.hpp"


namespace Bardlang::Exceptions {
    class LexerException : public BaseException {
        public:
            LexerException(std::string_view msg);
    };
}
