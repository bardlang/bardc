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


namespace Bardlang::Compiling {
    class Stack {
        std::map<std::string, std::uint32_t> m_VariableMap;
        std::uint32_t m_AvailableSlot;
        Stack *m_Parent;  // use pointer as it may be nullptr

        public:
            Stack();
            Stack(std::uint32_t offset, Stack *parent);

            inline std::uint32_t getOffset() const { return m_AvailableSlot; }
            inline std::uint32_t getVariableCount() const { return m_VariableMap.size(); }

            std::uint32_t declareVariable(const std::string& name);
            std::uint32_t getVariableId(const std::string& name);
    };
}
