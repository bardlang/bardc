/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Compiler class
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <filesystem>
#include <istream>


namespace Bardlang::Compiling {
    class Compiler {
        std::filesystem::path m_OutputPath;
        Utils::ErrorContainer m_Errors;
        bool m_EnableErrors;

        public:
            Compiler();

            inline void enableErrors(bool option = true) { m_EnableErrors = option; }
            inline void setOutput(const std::filesystem::path& path) { m_OutputPath = path; }

            void compile(const std::filesystem::path& path);
            void compile(std::istream& stream, std::string_view path = "<unknown>");
            void compile(Utils::SourceFile& input);

        private:
            void printErrors();
    };
}
