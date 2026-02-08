/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** UndeclaredVariableException
*/

#pragma once

#include "../CompileError/CompileError.hpp"


namespace Bardlang::Lexing {
    struct Token;
}

namespace Bardlang::Exceptions {
    class DoubleDeclaredVariableException: public CompileError {
        public:
            DoubleDeclaredVariableException(const Lexing::Token& variableToken);
            DoubleDeclaredVariableException(const std::string& variableName);

        private:
            static std::string generateMessage(const Lexing::Token& variableToken);
            static std::string generateMessage(const std::string& variableName);
    };
}
