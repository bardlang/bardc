/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** CompileError
*/

#pragma once

#include "../BaseException/BaseException.hpp"


namespace Bardlang::Exceptions {
    class CompileError : public BaseException {
        public:
            CompileError(std::string_view msg);
    };
}
