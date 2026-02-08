/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IndexedSet class
*/

#pragma once

#include <vector>


namespace Bardlang::Utils {
    template <typename L, typename T>
    concept LessImpl = requires(L cmp, T a, T b)
    {
        { cmp(a, b) } -> std::same_as<bool>;
    };

    template <typename T, LessImpl<T> L = std::less<T>>
    class IndexedSet {
        private:
            using Element = T;
            using Less = L;
            using Container = std::vector<Element>;

        public:
            using size_type = typename Container::size_type;
            using iterator = typename Container::iterator;
            using const_iterator = typename Container::const_iterator;

        private:
            const Less m_Less;
            Container m_Container;

        public:
            IndexedSet() : m_Less(), m_Container() {}

            /**
             * Insert a value if it isn't already
             * present in the set and return its
             * index.
             *
             * If the value already exists in the
             * set, the index is returned and
             * the container is left unchanged.
             */
            inline size_type insert(const Element& value)
            {
                Element cpy = value;

                insert(std::move(cpy));
            }

            inline size_type insert(Element&& value)
            {
                for (size_type i = 0; i < m_Container.size(); i++) {
                    if (isEquivalent(m_Container[i], value))
                        return i;
                }

                m_Container.push_back(std::move(value));
                return m_Container.size() - 1;
            }

            constexpr inline size_type size() const noexcept { return m_Container.size(); }

            constexpr iterator begin() noexcept { return m_Container.begin(); }
            constexpr const_iterator begin() const noexcept { return m_Container.begin(); }

            constexpr iterator end() noexcept { return m_Container.end(); }
            constexpr const_iterator end() const noexcept { return m_Container.end(); }

        private:
            /**
             * Two values a and b are considered
             * equivalent if:
             * - a < b is false
             * - b < a is false
             */
            inline bool isEquivalent(const Element& a, const Element& b)
            {
                return !m_Less(a, b) && !m_Less(b, a);
            }
    };
}
