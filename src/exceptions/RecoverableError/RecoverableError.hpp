/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** RecoverableError class
*/

#pragma once

#include <string_view>
#include <string>


namespace Bardlang::Exceptions {
    /**
     * RecoverableError base exception.
     *
     * This exception should be used for
     * all errors that the compiler can
     * recover from. This doesn't mean the
     * error will be ignored or treated as
     * a warning; the recoverability of the
     * error is used to emit more errors
     * if there are any, as opposed to stopping
     * at the first error that's thrown.
     *
     * Any exception that doesn't inherit from
     * RecoverableError is deemed critical, and
     * will immediately stop the compiler from
     * running, to the detriment of the user, which
     * is why it should be avoided if possible.
     */
    class RecoverableError : public std::exception {
        protected:
            std::string m_Message;

        public:
            RecoverableError() noexcept;
            RecoverableError(std::string_view msg);

            inline const char* what() const noexcept { return m_Message.c_str(); }
    };

};
