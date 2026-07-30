/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** SourceInfo struct
*/

#include "SourceInfo.hpp"
#include <Bardlang/utils.hpp>
#include <iomanip>


auto Bardlang::Utils::SourceInfo::operator+=(const SourceInfo& other) -> SourceInfo&
{
    if (index <= other.index) {
        length = std::max(length, other.index - index + other.length);
    } else {
        length = std::max(other.length, index - other.index + length);
        index = other.index;
    }

    return *this;
}

static bool isWhitespace(char c)
{
    return
        c == ' ' ||
        c == '\t';
}

static void printLine(std::ostream& output,
                      std::string_view colorSequence,
                      std::string& line,
                      std::size_t lineNb,
                      std::size_t highlightStart,
                      std::size_t highlightEnd,
                      Bardlang::Utils::SourceFile& source)
{
    if (!source.lineContent(lineNb, line))
        return;

    highlightEnd = line.length() - highlightEnd;

    static constexpr std::string_view resetSequence = "\033[0m";
    std::string lpadding = std::string(1 + source.lineCountWidth() + 1, ' ');

    std::string highlight(line.length(), '^');

    std::fill_n(highlight.begin(), highlightStart, ' ');
    auto end = highlight.begin();
    std::advance(end, highlightEnd);
    std::fill_n(end, line.length() - highlightEnd, ' ');

    output << ' ' << std::setw(source.lineCountWidth()) << std::setfill('0') << lineNb << " | " << line << '\n'
           << lpadding << "| " << colorSequence << highlight << resetSequence << '\n';
}

/**
 * TODO: Rework this; it's quite a mess.
 */
void Bardlang::Utils::SourceInfo::prettyPrint(Utils::SourceFile& source, std::ostream& output, std::string_view colorSequence) const
{
    static constexpr std::string_view resetSequence = "\033[0m";

    std::size_t firstLine = source.lineNumber(index);
    std::size_t lastLine  = source.lineNumber(index + length);
    std::string line;

    std::string lpadding = std::string(1 + source.lineCountWidth() + 1, ' ');
    std::size_t startColumn = index - source.lineStartPosition(firstLine);
    std::size_t endColumn = source.lineStartPosition(lastLine) + source.lineLength(lastLine) - (index + length);

    output << "File " << source.path() << ':' << firstLine << ':' << startColumn << ':' << '\n';

    printLine(output, colorSequence, line, firstLine, startColumn, firstLine == lastLine ? endColumn : 0, source);
    for (std::size_t lineNb = firstLine + 1; lineNb < lastLine; lineNb++)
        printLine(output, colorSequence, line, lineNb, 0, 0, source);
    if (lastLine != firstLine)
        printLine(output, colorSequence, line, lastLine, 0, endColumn, source);

    output << std::flush;
}
