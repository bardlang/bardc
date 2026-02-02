/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Lexer class
*/

#include "Lexer.hpp"
#include <Bardlang/exceptions.hpp>


Bardlang::Lexing::Lexer::Lexer(std::istream& input)
    : m_Input(input)
    , m_CharBuf()
    , m_Line(1)
    , m_Col(0)
    , m_Next('\0')
{
    int next = m_Input.get();

    if (next != EOF)
        m_Next = (char)next;
}

/**
 * Retrieves the next token from the input.
 *
 * Note:
 * In most cases, this will change the internal
 * state of the lexer.
 */
Bardlang::Lexing::Token Bardlang::Lexing::Lexer::getToken()
{
    skipIgnored();

    char current = consume();
    if (current == '\0')
        return createToken(TokenType::END);

    throw Exceptions::IllegalCharacterException(current, m_Line, m_Col);

    return createToken(TokenType::END);
}

/**
 * Creates a token using the lexer's
 * current internal state.
 *
 * This resets the character buffer that's
 * used to build the token's lexeme.
 *
 * The token will have the type specified
 * by the `type` parameter.
 */
Bardlang::Lexing::Token Bardlang::Lexing::Lexer::createToken(TokenType type)
{
    Token token = {
        type, m_CharBuf,
        m_Line, m_Col,
    };

    m_CharBuf.clear();
    return token;
}

/**
 * Consumes a character from the input
 * and returns it.
 *
 * Unlike `skip()`, `consume()` adds the
 * character to the resulting token's
 * lexeme.
 */
char Bardlang::Lexing::Lexer::consume()
{
    char c = skip();
    if (c == '\0')
        return c;

    m_CharBuf.push_back(c);
    return c;
}

/**
 * Skips a character and returns it.
 *
 * Skipped characters aren't added
 * to the resulting token's lexeme.
 */
char Bardlang::Lexing::Lexer::skip()
{
    char c = m_Next;
    if (c == '\0')
        return '\0';

    int next = m_Input.get();
    m_Next = next != EOF
        ? next
        : '\0';

    if (c == '\n') {
        m_Line++;
        m_Col = 0;
    } else {
        m_Col++;
    }

    return c;
}

/**
 * Retrieves the next character that
 * will get returned by a call to
 * `consume()` or `skip()`.
 */
char Bardlang::Lexing::Lexer::peek()
{
    return m_Next;
}

/**
 * Retrieves the character that
 * follows the character returned
 * by `peek()`.
 */
char Bardlang::Lexing::Lexer::peekNext()
{
    if (m_Input.eof())
        return '\0';

    return m_Input.peek();
}

/**
 * Skips all subsequent whitespace
 * without adding it to the current
 * token's lexeme.
 */
void Bardlang::Lexing::Lexer::skipWhitespace()
{
    while (isWhitespace(peek())) {
        skip();
    }
}

/**
 * Skips the subsequent comment, if
 * present. Returns `true` if a comment
 * was skipped and `false` otherwise.
 */
bool Bardlang::Lexing::Lexer::skipComment()
{
    if (peek() != '/' || peekNext() != '/')
        return false;

    skip();  // skip '/'
    skip();  // skip '/'

    char next = peek();
    while (next != '\n' && next != '\0') {
        skip();
        next = peek();
    }

    return true;
}

/**
 * Skips all subsequent ignored characters,
 * such that the next character is either
 * a useful character, an illegal character,
 * or EOF.
 */
void Bardlang::Lexing::Lexer::skipIgnored()
{
    while (true) {
        skipWhitespace();
        bool wasSkipped = skipComment();

        if (!wasSkipped)
            return;
    }
}

/**
 * Determines if the given character
 * is whitespace ignored by the
 * language.
 */
bool Bardlang::Lexing::Lexer::isWhitespace(char c)
{
    return
        (c == ' ') ||
        (c == '\t') ||
        (c == '\n');
}
