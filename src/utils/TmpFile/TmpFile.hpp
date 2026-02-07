/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TmpFile class
*/

#pragma once

#include <fstream>


namespace Bardlang::Utils {
    class TmpFile : public std::fstream {
        const std::string m_Path;

        public:
            TmpFile();
            ~TmpFile();

        private:
            static std::string generatePath();
    };
}
