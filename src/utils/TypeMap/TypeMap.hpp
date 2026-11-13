/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TypeMap class
*/

#pragma once

#include "../../types/IType.hpp"
#include <unordered_map>
#include <string>


namespace Bardlang::Utils {
    class TypeMap {
        std::unordered_map<std::string, std::shared_ptr<Types::IType>> m_Container;
        TypeMap* m_Parent;

        public:
            TypeMap();

            TypeMap submap();

            bool containsLocal(const std::string& name) const;
            bool contains(const std::string& name) const;

            std::shared_ptr<Types::IType> operator[](const std::string& name);
            std::weak_ptr<const Types::IType> operator[](const std::string& name) const;

            void loadDefaultTypes();
    };
}
