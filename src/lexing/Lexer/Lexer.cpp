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
    , m_Index(0)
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

    switch (current) {
        case ';': return createToken(TokenType::SEMICOLON);
        case '(': return createToken(TokenType::LPAREN);
        case ')': return createToken(TokenType::RPAREN);
        case '{': return createToken(TokenType::LBRACE);
        case '}': return createToken(TokenType::RBRACE);
        case ',': return createToken(TokenType::COMMA);
        case '+': return createToken(TokenType::OP_ADD);
        case '-': return createToken(TokenType::OP_SUB);
        case '*': return createToken(TokenType::OP_MUL);
        case '/': return createToken(TokenType::OP_DIV);
        case '%': return createToken(TokenType::OP_MOD);

        case '=': return createToken(match('=') ? TokenType::OP_EQUALS : TokenType::ASSIGN);
        case '!': return createToken(match('=') ? TokenType::OP_NEQUALS : TokenType::OP_NOT);
        case '<': return createToken(match('=') ? TokenType::OP_LT_EQ : TokenType::OP_LT);
        case '>': return createToken(match('=') ? TokenType::OP_GT_EQ : TokenType::OP_GT);

        case '"': return createString();

        case '\0': return createToken(TokenType::END);
    }

    if (isSymbol(current, true))
        return createSymbol();

    if (isDigit(current))
        return createNumber();

    throw Exceptions::IllegalCharacterException(createToken(TokenType::END));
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
        .type = type,
        .lexeme = m_CharBuf,
        .source = {
            .index = m_Index,
            .length = m_CharBuf.length(),
        }
    };

    m_CharBuf.clear();
    return token;
}

/**
 * Creates a symbol token out of the
 * current lexer's state.
 *
 * This assumes the first character of
 * the symbol is already taken care of.
 */
Bardlang::Lexing::Token Bardlang::Lexing::Lexer::createSymbol()
{
    while (isSymbol(peek())) {
        consume();
    }

    return createToken(getKeywordType(m_CharBuf));
}

/**
 * Creates a string literal token out of
 * the lexer's current state.
 *
 * This assumes the starting quote of the string
 * is the previously consumed character.
 */
Bardlang::Lexing::Token Bardlang::Lexing::Lexer::createString()
{
    m_CharBuf.pop_back();  // remove '"' in buffer

    char current = consume();
    while (current != '"' && current != '\n' && current != '\0') {
        current = consume();
    }

    if (current != '"') {
        m_CharBuf.clear();
        throw Exceptions::UnmatchedQuotesException({ m_Index, 1 });
    }

    m_CharBuf.pop_back();

    return createToken(TokenType::STRING_LITERAL);
}

/**
 * Creates either an integer literal or a floating-point
 * literal, based on the characters it receives.
 *
 * This assumes the first character of the
 * number is already taken care of.
 */
Bardlang::Lexing::Token Bardlang::Lexing::Lexer::createNumber()
{
    char next = peek();
    bool hasDot = false;

    while (isDigit(next) || next == '.') {
        if (next == '.' && hasDot) {
            m_CharBuf.clear();
            throw Exceptions::AmbiguousFloatingDotException({ m_Index, 1 });
        }

        if (next == '.')
            hasDot = true;

        consume();
        next = peek();
    }

    return createToken(hasDot ? TokenType::FLOAT_LITERAL : TokenType::INTEGER_LITERAL);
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
        ? (char)next
        : '\0';

    m_Index++;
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
 * Compares the next character from the
 * input to `c`. If both characters match,
 * the character is consumed and `true` is
 * returned. Otherwise, returns `false` and
 * leaves the lexer's state unchanged.
 */
bool Bardlang::Lexing::Lexer::match(char c)
{
    if (peek() != c)
        return false;

    consume();
    return true;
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

    skip();  // skip '\n'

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
    while (peek() != '\0') {
        skipWhitespace();
        bool wasSkipped = skipComment();

        if (!wasSkipped)
            return;
    }
}

/**
 * Uses a trie to retrieve the given
 * identifier's keyword type.
 *
 * If the given identifier doesn't correspond
 * to any keyword type, TokenType::SYMBOL is
 * returned instead.
 */
Bardlang::Lexing::TokenType Bardlang::Lexing::Lexer::getKeywordType(const std::string& identifier)
{
    switch (identifier[0]) {
        case 'b': return matchKeyword(identifier, "break", TokenType::BREAK);
        case 'c': return matchKeyword(identifier, "continue", TokenType::CONTINUE);
        case 'e': return matchKeyword(identifier, "else", TokenType::ELSE);
        case 'f': return matchKeyword(identifier, "for", TokenType::FOR);
        case 'i': return matchKeyword(identifier, "if", TokenType::IF);
        case 'r': return matchKeyword(identifier, "return", TokenType::RETURN);
        case 's': return matchKeyword(identifier, "scene", TokenType::SCENE);
        case 'w': return matchKeyword(identifier, "while", TokenType::WHILE);
        default: return TokenType::SYMBOL;
    }
}

/**
 * Returns the specified type if the
 * identifier matches the specified
 * reference, or TokenType::SYMBOL
 * otherwise.
 */
Bardlang::Lexing::TokenType Bardlang::Lexing::Lexer::matchKeyword(const std::string& id, std::string_view ref, Bardlang::Lexing::TokenType type)
{
    return id != ref
        ? TokenType::SYMBOL
        : type;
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

/**
 * Determines if the given character
 * represents a digit or not.
 */
bool Bardlang::Lexing::Lexer::isDigit(char c)
{
    return '0' <= c && c <= '9';
}

/**
 * Determines if the given character
 * is part of a symbol in Bardlang.
 */
bool Bardlang::Lexing::Lexer::isSymbol(char c, bool isFirst)
{
    if (isFirst && isDigit(c))
        return false;

    return
        ('a' <= c && c <= 'z') ||
        ('A' <= c && c <= 'Z') ||
        ('0' <= c && c <= '9') ||
        (c == '_');
}
