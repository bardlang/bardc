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
        std::unordered_map<std::string, std::unique_ptr<Types::IType>> m_Container;
        TypeMap* m_Parent;

        public:
            TypeMap(bool loadDefaults = true);

            TypeMap submap();

            bool containsLocal(const std::string& name) const;
            bool contains(const std::string& name) const;

            std::unique_ptr<Types::IType>& operator[](const std::string& name);
            const std::unique_ptr<Types::IType>& operator[](const std::string& name) const;

        private:
            void loadDefaultTypes();
    };
}
