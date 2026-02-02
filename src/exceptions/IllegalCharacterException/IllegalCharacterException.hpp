/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IllegalCharacterException
*/

#pragma once


#include "../LexerException/LexerException.hpp"


namespace Bardlang::Exceptions {
    class IllegalCharacterException : public LexerException {
        public:
            IllegalCharacterException(char offendingChar, std::size_t line, std::size_t col);
    };
}
