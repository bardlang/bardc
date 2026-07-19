/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** SourceFile class
*/

#pragma once

#include <fstream>
#include <vector>


namespace Bardlang::Utils {
    /**
     * SourceFile utility class.
     *
     * Source files are used to
     * make error reporting easier
     * by keeping track of where
     * each line in a text file is.
     *
     * Note:
     * The reason ifstreams are used
     * is to ensure portability across
     * most systems; the likelyhood that
     * a systems supports seeking on all
     * types of istreams is relatively
     * low, whereas most systems support
     * seeking on files.
     */
    class SourceFile {
        std::ifstream& m_File;
        std::vector<std::size_t> m_LinePositions;

        mutable std::size_t m_LinesLength;

        public:
            SourceFile(std::ifstream& file);

            inline std::size_t lines() const noexcept { return m_LinePositions.size() - 1; }
            inline bool lineExists(std::size_t line) const noexcept { return line != 0 && line < m_LinePositions.size(); }

            bool lineContent(std::size_t line, std::string& output);
            std::size_t lineNumber(std::size_t index);

            bool printLine(std::size_t line, std::ostream& output);

        private:
            std::size_t lineLength(std::size_t line);
            void scanFile();
    };
}
