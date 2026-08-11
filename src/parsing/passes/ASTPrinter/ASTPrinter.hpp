/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ASTPrinter utility
*/

#pragma once

#include <ostream>
#include <string>


namespace Bardlang::Parsing::Passes {
    class ASTPrinter {
        unsigned short m_Depth;
        std::ostream& m_Stream;

        public:
            ASTPrinter(std::ostream& stream);

            // TODO: implement for high-level nodes

        private:
            inline std::ostream& stream() { return m_Stream << std::string(m_Depth * 2, ' '); }
    };
}
