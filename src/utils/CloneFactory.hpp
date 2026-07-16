/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** CloneFactory class
*/

#pragma once

#include "Concepts.hpp"
#include <unordered_map>
#include <type_traits>


namespace Bardlang::Utils {
    template <NamedClonable T>
    class CloneFactory {
        using Base = T;
        using BasePtr = std::unique_ptr<Base>;

        std::unordered_map<std::string_view, BasePtr> m_Types;

        public:
            CloneFactory() noexcept
                : m_Types()
            {

            }

            /**
             * Small utility function to
             * make registering new types
             * easier when possible (see
             * other registerType overload
             * for more information).
             */
            template <std::derived_from<Base> D>
                requires (std::is_default_constructible_v<D>)
            void registerType()
            {
                registerType(std::make_unique<D>());
            }

            /**
             * Registers a new type to be
             * available in the factory.
             */
            template <std::derived_from<Base> D>
            void registerType(std::unique_ptr<D>&& type)
            {
                auto [it, success] = m_Types.emplace(type->name(), nullptr);

                if (!success)
                    return;

                auto& [_, emplacedType] = *it;
                emplacedType = std::move(type);
            }

            /**
             * Attempts to create a value of
             * the type with the specified
             * name. If no type with the specified
             * name exists, nullptr is returned instead.
             */
            BasePtr create(std::string_view name) const
            {
                auto typeIt = m_Types.find(name);

                if (typeIt == m_Types.end())
                    return nullptr;

                auto& [_, type] = *typeIt;
                return type->clone();
            }
    };
}
