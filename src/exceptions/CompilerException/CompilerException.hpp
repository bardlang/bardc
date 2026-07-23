/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** CompilerException class
*/

#pragma once

#include "../RecoverableException/RecoverableException.hpp"


namespace Bardlang::Exceptions {
    class CompilerException : public RecoverableException {
        static constexpr std::string_view EMITTER = "compiler";

        public:
            CompilerException() noexcept;
            CompilerException(std::string_view message, std::optional<Utils::SourceInfo> source = std::nullopt);
            CompilerException(Utils::SourceInfo source);
    };
}
