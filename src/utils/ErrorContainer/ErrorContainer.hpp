/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** ErrorContainer class
*/

#pragma once

#include <exception>
#include <ostream>
#include <vector>


namespace Bardlang::Exceptions {
    class Exception;
}

namespace Bardlang::Utils {
    class SourceFile;

    class ErrorContainer {
        SourceFile* m_Source;
        std::vector<std::exception_ptr> m_Errors;
        std::vector<std::exception_ptr> m_Warnings;

        public:
            ErrorContainer() noexcept;

            void setSource(SourceFile& source) noexcept { m_Source = &source; }

            /**
             * Note:
             * Emitter functions (e.g. ~emitError~ and ~emitWarning~)
             * may only be called in exception contexts, i.e. in a
             * ~catch~ block.
             */
            inline void emitError() { saveException(m_Errors); }
            inline void emitWarning() { saveException(m_Warnings); }

            void print(std::ostream& output);

            inline operator bool() const noexcept { return !m_Errors.empty(); }

        private:
            static void saveException(std::vector<std::exception_ptr>& container);
            void printException(std::ostream& output, std::exception_ptr&& except, bool isWarning = false);
    };
}
