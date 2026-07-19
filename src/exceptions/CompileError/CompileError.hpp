/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** CompileError
*/

#pragma once

#include "../RecoverableError/RecoverableError.hpp"


namespace Bardlang::Exceptions {
    class CompileError : public RecoverableError {
        public:
            CompileError(std::string_view msg);
    };
}
