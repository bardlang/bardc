/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ConstantPool class
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <cstdint>
#include <vector>
#include <span>


namespace Bardlang::Compiling {
    class ConstantPool {
        std::vector<std::uint8_t> m_DataPool;

        public:
            ConstantPool();

            constexpr std::size_t size() const noexcept { return m_DataPool.size(); }

            template <Utils::NumberType T>
            std::size_t add(T value)
            {
                ssize_t position = findValue(value);
                if (position >= 0)
                    return position;

                std::size_t index = m_DataPool.size();
                std::uint8_t* valueBytes = reinterpret_cast<uint8_t*>(&valueBytes);

                for (std::size_t i = 0; i < sizeof(T); i++)
                    m_DataPool.push_back(valueBytes[i]);

                return index;
            }

            constexpr operator std::span<std::uint8_t>() noexcept             { return m_DataPool; }
            constexpr operator std::span<const std::uint8_t>() const noexcept { return m_DataPool; }

        private:
            template <Utils::NumberType T>
            ssize_t findValue(T value)
            {
                if (m_DataPool.size() < sizeof(T))
                    return -1;

                std::uint8_t* valueBytes = reinterpret_cast<uint8_t*>(&valueBytes);
                std::size_t end = m_DataPool.size() - sizeof(T) + 1;

                for (std::size_t i = 0; i < end; i++) {
                    std::size_t j;

                    for (j = 0; j < sizeof(T); j++) {
                        if (valueBytes[j] == m_DataPool[i + j])
                            continue;
                        break;
                    }

                    if (j == sizeof(T))
                        return i;
                }

                return -1;
            }
    };
}
