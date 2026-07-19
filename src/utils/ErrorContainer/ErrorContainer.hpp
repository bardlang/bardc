/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ErrorContainer class
*/

#pragma once

#include <ostream>
#include <vector>
#include <string>


namespace Bardlang::Utils {
    class ErrorContainer {
        std::vector<std::string> m_Errors;
        std::vector<std::string> m_Warnings;

        public:
            ErrorContainer() noexcept;

            void emitError(const std::exception& err);
            void emitError(std::string_view msg);

            void emitWarning(std::string_view msg);

            void print(std::ostream& output);

            inline operator bool() const noexcept { return m_Errors.size() != 0; }
    };
}
