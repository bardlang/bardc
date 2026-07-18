/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ConstVariableAssignmentError
*/


#pragma once

#include "../CompileError/CompileError.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class ConstVariableAssignmentError : public CompileError {
        public:
            ConstVariableAssignmentError(const Lexing::Token& variable);

        private:
            static std::string generateMessage(const Lexing::Token& variable);
    };
}
