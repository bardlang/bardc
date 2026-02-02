/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BaseException
*/

#pragma once

#include <string_view>
#include <string>


namespace Bardlang::Exceptions {
    class BaseException : public std::exception {
        std::string m_Message;

        public:
            BaseException(std::string_view msg);

            inline const char *what() const noexcept override { return m_Message.c_str(); }
    };
}
