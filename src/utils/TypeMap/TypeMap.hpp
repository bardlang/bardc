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
#include <vector>


namespace Bardlang::Utils {
    class TypeMap {
        struct Scope {
            std::unordered_map<std::string, Types::IType*> types;
        };

        std::vector<std::unique_ptr<Types::IType>> m_Types;
        std::vector<Scope> m_Scopes;

        public:
            TypeMap();

            void startScope();
            void endScope();

            inline void registerType(const std::string& name, const Types::IType& type) { return registerType(name, type.clone()); }
            void registerType(const std::string& name, std::unique_ptr<Types::IType>&& type);

            bool containsLocal(const std::string& name) const;
            bool contains(const std::string& name) const;

            const Types::IType* operator[](const std::string& name) const;

        private:
            void loadDefaultTypes();
    };
}
