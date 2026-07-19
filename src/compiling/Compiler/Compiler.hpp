/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler class
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <string_view>
#include <istream>
#include <string>


namespace Bardlang::Compiling {
    class Compiler {
        std::string m_OutputPath;
        Utils::ErrorContainer m_Errors;
        bool m_EnableErrors;

        public:
            Compiler();

            inline void enableErrors(bool option = true) { m_EnableErrors = option; }
            inline void setOutput(std::string_view path) { m_OutputPath = path; }

            void compile(std::string_view input);
            void compile(std::istream& input);
            void compile(std::istream& input, std::ostream& output);
    };
}
