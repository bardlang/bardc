/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** SourceFile class
*/

#include "SourceFile.hpp"
#include <iomanip>
#include <cmath>


Bardlang::Utils::SourceFile::SourceFile(std::istream& file, std::string_view path)
    : m_FilePath(path)
    , m_File(file)
    , m_LinePositions()
{
    scanFile();
}

/**
 * Returns the position of the
 * first byte of the specified
 * line, if it exists.
 *
 * If the given line doesn't exist,
 * an out_of_range error is thrown.
 */
std::size_t Bardlang::Utils::SourceFile::lineStartPosition(std::size_t line) const
{
    if (!lineExists(line))
        throw std::out_of_range("lineStartPosition: line out of range");

    // line 1 doesn't start with '\n', so don't skip first char
    return m_LinePositions[line - 1] + (line != 1);
}

/**
 * Returns the length of the
 * given line in bytes, without
 * counting the ending newline.
 */
std::size_t Bardlang::Utils::SourceFile::lineLength(std::size_t line) const
{
    if (!lineExists(line))
        return 0;

    // -1 to skip the ending '\n'
    return m_LinePositions[line] - m_LinePositions[line - 1] - 1;
}

/**
 * Returns the line the specified
 * index is on. If the index is on
 * a newline, it will be counted as
 * part of the previous line, since
 * lines start *after* newlines.
 *
 * Example:
 * file contains: "abc\ndef\nghi\n"
 *
 * std::size_t ePosition = 5;                // index of 'e'
 * std::cout << lineNumber(5) << std::endl;  // prints 2 since 'e' is on the second line
 *
 * Note:
 * Uses binary search to find the
 * appropriate line.
 */
std::size_t Bardlang::Utils::SourceFile::lineNumber(std::size_t index) const
{
    if (index == 0)
        return 1;
    if (index >= m_LinePositions.back())
        return m_LinePositions.size() - 1;

    std::size_t currentLine = m_LinePositions.size() / 2;
    std::size_t currentSize = currentLine;

    while (currentLine < m_LinePositions.size()) {
        if (m_LinePositions[currentLine] < index && index <= m_LinePositions[currentLine + 1])
            return currentLine + 1;

        currentSize = currentSize > 1
            ? currentSize / 2
            : currentSize;

        if (index > m_LinePositions[currentLine + 1])
            currentLine += currentSize;
        else
            currentLine -= currentSize;
    }

    return currentLine;
}

/**
 * Fills the given output string
 * with the contents of the specified
 * line (without the ending '\n').
 *
 * Returns true on success, and false if
 * the file stream doesn't have the
 * specified line.
 *
 * Note:
 * Lines start at 1.
 */
bool Bardlang::Utils::SourceFile::lineContent(std::size_t line, std::string& output)
{
    if (!lineExists(line))
        return false;

    std::size_t length = lineLength(line);
    std::size_t start = lineStartPosition(line);

    output.resize(length);

    // valid empty lines exist
    if (length != 0) {
        m_File.clear();
        m_File.seekg(start, std::ios::beg);
        m_File.read(output.data(), length);
    }

    return true;
}

/**
 * Attempts to print the given
 * line onto the output stream.
 */
bool Bardlang::Utils::SourceFile::printLine(std::size_t line, std::ostream& output)
{
    std::string content;

    if (!lineContent(line, content))
        return false;

    output << " "
           << std::setw(m_LinesLength) << std::setfill('0') << line
           << " | " << content
           << std::endl;

    return true;
}

/**
 * Scans the whole file and keeps track of
 * where lines start by filling the m_LinePositions
 * vector.
 *
 * At the end of this function, the vector has the
 * following strong guarantees:
 * 1. m_LinePositions.front() == 0
 * 2. m_LinePositions.back()  == file length
 * 3. m_LinePositions[x] < m_LinePositions[x + 1] for all x in [0; m_LinePositions.size() - 1]
 * 4. m_LinePositions.empty() == false (consequence of 1. and 2.)
 */
void Bardlang::Utils::SourceFile::scanFile()
{
    m_LinePositions.push_back(0);

    m_File.clear();
    m_File.seekg(0, std::ios::beg);

    // Note: we have to manually keep track
    // of the position instead of relying on
    // m_File.tellg(), since there are no
    // guarantees with istream on whether
    // m_File.seekg(0) is the same as
    // m_File.seekg(0, std::ios::beg).
    //
    // Since we want to allow users to jump
    // to a given index (which usually won't
    // come from m_File.tellg()), we must keep
    // track of positions ourselves to ensure
    // portability.
    char current;
    std::size_t position = 0;
    while (m_File.read(&current, 1)) {
        if (current == '\n')
            m_LinePositions.push_back(position);

        position++;
    }

    m_LinePositions.push_back(position);
    m_LinesLength = std::ceil(std::log10(lines()));

    m_File.clear();
    m_File.seekg(0, std::ios::beg);
    m_File.clear();
}
