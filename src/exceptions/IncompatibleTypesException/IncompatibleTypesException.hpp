/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IncompatibleTypesException
*/

#pragma once

#include "../CompileError/CompileError.hpp"


namespace Bardlang::Compiling {
    class IType;
}

namespace Bardlang::Exceptions {
    class IncompatibleTypesException : public CompileError {
        public:
            IncompatibleTypesException(const Compiling::IType& a, const Compiling::IType& b);

        private:
            static std::string generateMessage(const Compiling::IType& a, const Compiling::IType& b);
    };
}
