/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** SourceFile class
*/

#pragma once

#include <istream>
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
     * The file path parameter is used
     * to provide a location for the
     * source code, meaning it doesn't
     * /need/ to be a real, valid file
     * path, as long as the user understands
     * where the source comes from.
     *
     * Important note:
     * The given istream *must* support
     * seeking. As such, the given stream
     * will usually be a stringstream or
     * a filestream to ensure portability.
     */
    class SourceFile {
        std::string m_FilePath;
        std::istream& m_File;
        std::vector<std::size_t> m_LinePositions;

        mutable std::size_t m_LinesLength;

        public:
            SourceFile(std::istream& file, std::string_view path = "<unknown>");

            inline std::string_view path() const noexcept { return m_FilePath; }
            inline std::istream& handle() noexcept { return m_File; }

            inline std::size_t lines() const noexcept { return m_LinePositions.size() - 1; }
            inline std::size_t lineCountWidth() const noexcept { return m_LinesLength; }

            inline bool lineExists(std::size_t line) const noexcept { return line != 0 && line < m_LinePositions.size(); }

            std::size_t lineStartPosition(std::size_t line) const;
            std::size_t lineLength(std::size_t line) const;
            std::size_t lineNumber(std::size_t index) const;
            bool lineContent(std::size_t line, std::string& output);
            bool printLine(std::size_t line, std::ostream& output);

        private:
            void scanFile();
    };
}
