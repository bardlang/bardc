/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ScopeMap utility type
*/

#pragma once

#include <Bardlang/exceptions.hpp>
#include <cstddef>
#include <unordered_map>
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
            static constexpr ScopeID NULL_SCOPE = 0;

        private:
            struct Scope {
                T data;
                ScopeID id;
                ScopeID parent;
                std::vector<ScopeID> children;

                template <typename ...Args>
                constexpr Scope(Args ...args) noexcept(std::is_nothrow_constructible_v<T, Args...>)
                    : data(args...)
                    , id(0)
                    , parent(0)
                    , children()
                {
                }
            };


        private:
            std::unordered_map<ScopeID, std::size_t> m_ScopeIdToIndex;
            std::unordered_map<std::size_t, ScopeID> m_IndexToScopeId;

            std::vector<Scope> m_Scopes;

            ScopeID m_GlobalScope;
            ScopeID m_NextScope;

        public:
            constexpr ScopeMap() noexcept
                : m_ScopeIdToIndex()
                , m_IndexToScopeId()
                , m_Scopes()
                , m_GlobalScope(NULL_SCOPE)
                , m_NextScope(1)
            {
            }

            ScopeMap(const ScopeMap& other) = delete;
            ScopeMap(ScopeMap&& other) noexcept
                : ScopeMap()
            {
                swap(other);
            }

            /**
             * Determines whether the scope
             * is empty or not.
             */
            [[nodiscard]] constexpr bool empty() const noexcept { return m_Scopes.empty(); }

            /**
             * Retrieves the ID of the global
             * scope. If the global scope hasn't
             * been created yet, NULL_SCOPE is
             * returned instead.
             */
            [[nodiscard]] constexpr ScopeID globalID() const noexcept { return m_GlobalScope; }

            /**
             * Retrieves the data stored in the
             * global scope.
             */
            [[nodiscard]] inline T& global() { return at(globalID()); }
            [[nodiscard]] inline const T& global() const { return at(globalID()); }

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

                std::size_t index = m_Scopes.size();
                Scope& scope = m_Scopes.emplace_back(args...);  // user-defined construction, so may very well throw
                scope.id = m_NextScope++;

                m_IndexToScopeId[index] = scope.id;
                m_ScopeIdToIndex[scope.id] = index;
                m_GlobalScope = scope.id;

                return scope.id;
            }

            /**
             * Creates a new scope
             * under the specified
             * parent scope.
             */
            template <typename ...Args>
            ScopeID emplace(ScopeID parent, Args... args)
            {
                Scope& parentScope = getScope(parent);  // may throw if parent is invalid

                std::size_t index = m_Scopes.size();
                Scope& scope = m_Scopes.emplace_back(args...);  // user-defined construction, so may very well throw

                scope.id = m_NextScope++;
                scope.parent = parent;
                parentScope.children.push_back(scope.id);

                m_IndexToScopeId[index] = scope.id;
                m_ScopeIdToIndex[scope.id] = index;

                return scope.id;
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
                if (scope == NULL_SCOPE)
                    return;

                Scope& currentScope = getScope(scope);

                for (auto subscope : currentScope.children)
                    remove(subscope);

                if (currentScope.parent != NULL_SCOPE) {
                    Scope& parent = getScope(currentScope.parent);
                    auto it = std::find(parent.children.begin(), parent.children.end(), scope);
                    if (it != parent->children.end())
                        parent->children.erase(it);
                } else {
                    m_GlobalScope = NULL_SCOPE;
                }

                deleteScope(currentScope);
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
            inline void clear() { remove(globalID()); }

            /**
             * Returns the ID of the
             * specified scope's parent.
             * If the scope doesn't have
             * a parent, an ID of 0 is
             * returned instead.
             */
            inline ScopeID parent(ScopeID scope) const noexcept { return getScope(scope).parent; }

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

            [[nodiscard]] constexpr bool contains(ScopeID scope) const { return m_ScopeIdToIndex.contains(scope); }


            constexpr void swap(ScopeMap& other) noexcept
            {
                std::swap(m_ScopeIdToIndex, other.m_ScopeIdToIndex);
                std::swap(m_IndexToScopeId, other.m_IndexToScopeId);
                std::swap(m_Scopes,         other.m_Scopes);
                std::swap(m_GlobalScope,    other.m_GlobalScope);
                std::swap(m_NextScope,      other.m_NextScope);
            }

            constexpr ScopeMap& operator=(ScopeMap&& other) noexcept { swap(other); return *this; }

            [[nodiscard]] inline T& at(ScopeID scope) { return getScope(scope).data; }
            [[nodiscard]] inline const T& at(ScopeID scope) const { return getScope(scope).data; }

            [[nodiscard]] T& operator[](ScopeID scope) { return at(scope); }
            [[nodiscard]] const T& operator[](ScopeID scope) const { return at(scope); }

        private:
            inline Scope& getScope(ScopeID scope) { return m_Scopes[m_ScopeIdToIndex.at(scope)]; }
            inline const Scope& getScope(ScopeID scope) const { return m_Scopes[m_ScopeIdToIndex.at(scope)]; }

            std::size_t getIndexFromScope(ScopeID scope) const
            {
                auto it = m_ScopeIdToIndex.find(scope);
                if (it == m_ScopeIdToIndex.end())
                    throw Exceptions::Exception("ScopeMap::getIndexFromScope(): specified scope isn't part of the map");

                return it->second;
            }

            void deleteScope(Scope& scope)
            {
                std::size_t index = m_ScopeIdToIndex.at(scope.id);
                ScopeID scopeId = scope.id;

                if (index != m_Scopes.size() - 1)
                    swapScopes(scope, m_Scopes.back());
                m_Scopes.pop_back();

                m_ScopeIdToIndex.erase(scopeId);
                m_IndexToScopeId.erase(index);
            }

            void swapScopes(Scope& a, Scope& b)
            {
                std::size_t indexA = m_ScopeIdToIndex.at(a.id);
                std::size_t indexB = m_ScopeIdToIndex.at(b.id);

                m_ScopeIdToIndex[a.id] = indexB;
                m_ScopeIdToIndex[b.id] = indexA;

                m_IndexToScopeId[indexA] = b.id;
                m_IndexToScopeId[indexB] = a.id;

                std::swap(a, b);
            }
    };
}
