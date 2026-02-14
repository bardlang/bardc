/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Stack class
*/

#pragma once

#include <cstdint>
#include <string>
#include <map>


namespace Bardlang::Lexing {
    class Token;
}

namespace Bardlang::Compiling {
    class Stack {
        static std::uint32_t s_VariableID;
        static std::uint32_t s_TypeID;

        std::map<std::string, std::uint32_t> m_VariableMap;
        std::map<std::string, std::uint32_t> m_TypeMap;
        Stack *m_Parent;  // use pointer as it may be null

        public:
            Stack();
            Stack(Stack *parent);

            std::uint32_t declareVariable(const std::string& name);
            std::uint32_t defineType(const std::string& name);

            std::uint32_t getVariableId(const Lexing::Token& name) const;
            std::uint32_t getTypeId(const Lexing::Token& type) const;
    };
}
