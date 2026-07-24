/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** RecoverableException class
*/

#pragma once

#include "../Exception/Exception.hpp"


namespace Bardlang::Exceptions {
    /**
     * RecoverableException class.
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
     * RecoverableException is deemed critical, and
     * will immediately stop the compiler from
     * running, to the detriment of the user, which
     * is why it should be avoided if possible.
     */
    class RecoverableException : public Exception {
        static constexpr std::string_view DEFAULT_EMITTER = "<unknown source>";

        protected:
            std::string_view m_Emitter;  // where the error comes from, e.g. "lexer", "parser", etc...

        public:
            RecoverableException() noexcept;
            RecoverableException(Utils::SourceInfo source, std::string_view emitter = DEFAULT_EMITTER);

            inline std::string_view emitter() const noexcept { return m_Emitter; }
    };
}
