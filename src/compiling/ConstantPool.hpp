/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ConstantPool class
*/

#pragma once

#include "DataPool.hpp"


namespace Bardlang::Compiling {
    class ConstantPool : public DataPool {
        public:
            using DataPool::DataPool;

            template <Utils::NumberType T>
            std::size_t emit(T value)
            {
                ssize_t position = findValue(value);
                if (position >= 0)
                    return position;

                return DataPool::emit(value);
            }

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
