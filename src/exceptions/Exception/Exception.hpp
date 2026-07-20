/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Exception class
*/

#pragma once

#include <string_view>
#include <string>


namespace Bardlang::Exceptions {
    /**
     * Bardlang's Exception base class.
     *
     * All exceptions in the Bardlang::Exceptions
     * namespace inherit from this class (directly
     * or not).
     */
    class Exception : public std::exception {
        protected:
            std::string m_Message;

        public:
            Exception() noexcept;
            Exception(std::string_view msg);

            inline const char* what() const noexcept override { return m_Message.c_str(); }
    };
}
