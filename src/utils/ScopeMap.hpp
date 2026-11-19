/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ScopeMap utility type
*/

#pragma once

#include <Bardlang/exceptions.hpp>
#include <type_traits>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <span>


namespace Bardlang::Utils {
    template <typename T>
    class ScopeMap {
        public:
            using ScopeID = std::uint64_t;

        private:
            struct Scope {
                T data;
                ScopeID parent;
                std::vector<ScopeID> children;

                template <typename ...Args>
                constexpr Scope(Args ...args) noexcept(std::is_nothrow_constructible_v<T, Args...>)
                    : data(args...)
                    , parent(0)
                    , children()
                {
                }
            };


        private:
            Scope* m_GlobalScope;

        public:
            constexpr ScopeMap() noexcept
                : m_GlobalScope(nullptr)
            {

            }

            ScopeMap(const ScopeMap& other) = delete;
            ScopeMap(ScopeMap&& other) noexcept
                : ScopeMap()
            {
                swap(other);
            }

            ~ScopeMap()
            {
                clear();
            }

            /**
             * Determines whether the scope
             * is empty or not.
             */
            [[nodiscard]] constexpr bool empty() const noexcept { return m_GlobalScope; }

            /**
             * Retrieves the data stored in the
             * global scope.
             */
            [[nodiscard]] inline T& global() { return at(globalID()); }
            [[nodiscard]] inline const T& global() const { return at(globalID()); }

            /**
             * Retrieves the ID of the global
             * scope. This is only possible
             * if the global scope has been
             * created.
             */
            [[nodiscard]] ScopeID globalID() const
            {
                if (empty())
                    throw Exceptions::Exception("ScopeMap::globalID() with unconstructed global scope");
                return getScopeID(m_GlobalScope);
            }

            /**
             * Determines if the specified
             * scope is part of this scope
             * map.
             */
            [[nodiscard]] bool contains(ScopeID scope) const noexcept
            {
                if (empty() || scope == 0)
                    return false;

                const auto* scopePtr = getScope(scope);

                if (!scopePtr->parent)
                    return scopePtr == &m_GlobalScope;

                return contains(scopePtr->parent);
            }

            /**
             * Creates a new top-level
             * scope.
             *
             * Note: this function may
             * only be called if the
             * global scope hasn't
             * been defined yet.
             */
            template <typename ...Args>
            ScopeID emplace(Args... args)
            {
                if (!empty())
                    throw Exceptions::Exception("ScopeMap::emplace() with existing global scope (add parent scope)");

                auto* scope = new Scope(args...);  // user-defined construction, so may very well throw
                m_GlobalScope = scope;
                return getScopeID(m_GlobalScope);
            }

            /**
             * Creates a new scope
             * under the specified
             * parent scope.
             */
            template <typename ...Args>
            ScopeID emplace(ScopeID parent, Args... args)
            {
                auto* scope = new Scope(args...);  // user-defined construction, so may very well throw
                auto* parentScope = getScope(parent);

                parentScope->children.push_back(getScopeID(scope));
                scope->parent = getScopeID(parentScope);

                return getScopeID(scope);
            }

            /**
             * Removes a scope and all
             * subsequent child scopes.
             *
             * Note:
             * This invalidates all
             * references to the
             * specified scope, as well
             * as all scopes defined under
             * the specified scope.
             */
            void remove(ScopeID scope)
            {
                if (scope == 0)
                    return;

                auto* scopePtr = getScope(scope);

                for (auto subscope : scopePtr->children)
                    remove(subscope);

                if (scopePtr->parent != 0) {
                    auto* parent = getScope(scopePtr->parent);
                    auto it = std::find(parent->children.begin(), parent->children.end(), scope);
                    if (it != parent->children.end())
                        parent->children.erase(it);
                } else {
                    m_GlobalScope = nullptr;
                }

                delete scopePtr;
            }

            /**
             * Returns the ID of the
             * specified scope's parent.
             * If the scope doesn't have
             * a parent, an ID of 0 is
             * returned instead.
             */
            inline ScopeID parent(ScopeID scope) const noexcept { return getScopeID(getScope(scope)->parent); }

            /**
             * Returns the IDs of the
             * specified scope's children.
             *
             * If the scope has no children,
             * or if the scope is invalid, an
             * empty span is returned.
             */
            inline std::span<const ScopeID> children(ScopeID scope) const noexcept
            {
                const Scope* scopePtr = getScope(scope);
                return scopePtr->children;
            }

            /**
             * Clears the scope map,
             * deleting the contained
             * data. This function is
             * equivalent to calling
             * remove() on the global
             * scope.
             *
             * Note:
             * This invalidates all
             * references to scopes.
             */
            inline void clear() { remove(getScopeID(m_GlobalScope)); }

            inline T& at(ScopeID scope)
            {
                if (scope == 0)
                    throw Exceptions::Exception("ScopeMap::at() with invalid scope");

                auto* scopePtr = getScope(scope);
                return scopePtr->data;
            }

            inline const T& at(ScopeID scope) const
            {
                if (scope == 0)
                    throw Exceptions::Exception("ScopeMap::at() with invalid scope");

                const auto* scopePtr = getScope(scope);
                return scopePtr->data;
            }

            constexpr void swap(ScopeMap& other) noexcept
            {
                std::swap(m_GlobalScope, other.m_GlobalScope);
            }
            constexpr ScopeMap& operator=(ScopeMap&& other) noexcept { swap(other); return *this; }

            T& operator[](ScopeID scope) { return at(scope); }
            const T& operator[](ScopeID scope) const { return at(scope); }

        private:
            Scope* getScope(ScopeID scope) noexcept
            {
                return reinterpret_cast<Scope*>(scope);
            }

            const Scope* getScope(ScopeID scope) const noexcept
            {
                return reinterpret_cast<const Scope*>(scope);
            }

            ScopeID getScopeID(const Scope* scope) const noexcept
            {
                return reinterpret_cast<ScopeID>(scope);
            }
    };
}
