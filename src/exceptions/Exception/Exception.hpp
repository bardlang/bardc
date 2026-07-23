/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Exception class
*/

#pragma once

#include "../../utils/SourceInfo/SourceInfo.hpp"
#include <string_view>
#include <optional>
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
            std::optional<Utils::SourceInfo> m_SourceInfo;

        public:
            Exception() noexcept;
            Exception(std::string_view msg);

            inline const std::optional<Utils::SourceInfo>& source() const noexcept { return m_SourceInfo; }
            inline const char* what() const noexcept override { return m_Message.c_str(); }
    };
}
