/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** DataPool class
*/

#pragma once

#include <Bardlang/utils.hpp>
#include <IR/bytecode.hpp>
#include <cstdint>
#include <vector>
#include <span>


namespace Bardlang::Compiling {
    class DataPool {
        protected:
            std::vector<std::uint8_t> m_DataPool;

        public:
            constexpr DataPool() noexcept : m_DataPool() {}

            constexpr std::size_t size() const noexcept { return m_DataPool.size(); }

            template <Utils::NumberType T>
            std::size_t emit(T value)
            {
                std::size_t index = m_DataPool.size();

                const std::uint8_t* valueBytes = reinterpret_cast<const uint8_t*>(&valueBytes);
                for (std::size_t i = 0; i < sizeof(T); i++)
                    m_DataPool.push_back(valueBytes[i]);

                return index;
            }

            constexpr std::uint8_t* data() noexcept { return m_DataPool.data(); }
            constexpr const std::uint8_t* data() const noexcept { return m_DataPool.data(); }
            constexpr operator std::span<std::uint8_t>() noexcept             { return m_DataPool; }
            constexpr operator std::span<const std::uint8_t>() const noexcept { return m_DataPool; }
    };
}
