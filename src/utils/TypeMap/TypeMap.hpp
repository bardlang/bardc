/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TypeMap utility class
*/

#pragma once

#include "../ScopeMap.hpp"
#include <Bardlang/types.hpp>  // FIXME: remove
#include <unordered_map>
#include <memory>
#include <string>


namespace Bardlang::Types { class IType; }
namespace Bardlang::Lexing { struct Token; }

namespace Bardlang::Utils {
    class TypeMap : public ScopeMap<std::unordered_map<std::string, std::unique_ptr<Types::IType>>> {
        public:
            TypeMap() noexcept;

            /**
             * Retrieves a reference to the
             * type defined to be <name>.
             * The type is looked for in
             * the specified scope, as well
             * as all parent scopes, until the
             * global scope is reached.
             *
             * An exception is thrown if the
             * type doesn't exist in the scope
             * or any of its parent scopes.
             */
            const Types::IType& get(ScopeID scope, const std::string& name) const;

            /**
             * Retrieves a reference to the
             * type defined to be <name>.
             * The type is looked for in
             * the specified scope, as well
             * as all parent scopes, until the
             * global scope is reached.
             *
             * An exception is thrown if the
             * type doesn't exist in the scope
             * or any of its parent scopes.
             */
            const Types::IType& get(ScopeID scope, const Lexing::Token& name) const;

            /**
             * Determines if the specified name
             * is associated to a type in the
             * specified scope (or any of its
             * parent scopes).
             */
            bool contains(ScopeID scope, const std::string& name) const noexcept;
            bool contains(ScopeID scope, const Lexing::Token& name) const noexcept;

        private:
            /**
             * Attempts to find a type in the
             * specified scope. If the type
             * isn't in the specified scope,
             * this function will attempt to
             * find the type in the parent
             * scope.
             *
             * If the specified type doesn't
             * exist anywhere, `global().end()`
             * is returned instead.
             */
            std::unordered_map<std::string, std::unique_ptr<Types::IType>>::const_iterator find(ScopeID scope, const std::string& name) const noexcept;
    };
}
