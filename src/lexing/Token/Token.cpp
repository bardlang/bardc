/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Token struct
*/

#include "Token.hpp"


std::string std::to_string(Bardlang::Lexing::TokenType type)
{
    switch (type) {
        // Single character:
        case Bardlang::Lexing::TokenType::SEMICOLON: return "semicolon";
        case Bardlang::Lexing::TokenType::LPAREN:    return "lparen";
        case Bardlang::Lexing::TokenType::RPAREN:    return "rparen";
        case Bardlang::Lexing::TokenType::LBRACE:    return "lbrace";
        case Bardlang::Lexing::TokenType::RBRACE:    return "rbrace";
        case Bardlang::Lexing::TokenType::COMMA:     return "comma";
        case Bardlang::Lexing::TokenType::ASSIGN:    return "assign";
        case Bardlang::Lexing::TokenType::OP_ADD:    return "op_add";
        case Bardlang::Lexing::TokenType::OP_SUB:    return "op_sub";
        case Bardlang::Lexing::TokenType::OP_MUL:    return "op_mul";
        case Bardlang::Lexing::TokenType::OP_DIV:    return "op_div";
        case Bardlang::Lexing::TokenType::OP_MOD:    return "op_mod";
        case Bardlang::Lexing::TokenType::OP_LT:     return "op_lt";
        case Bardlang::Lexing::TokenType::OP_GT:     return "op_gt";

        // Two-character:
        case Bardlang::Lexing::TokenType::OP_EQUALS:  return "op_equals";
        case Bardlang::Lexing::TokenType::OP_NEQUALS: return "op_nequals";
        case Bardlang::Lexing::TokenType::OP_LT_EQ:   return "op_lt_eq";
        case Bardlang::Lexing::TokenType::OP_GT_EQ:   return "op_gt_eq";

        // Keywords:
        case Bardlang::Lexing::TokenType::RETURN:   return "return";
        case Bardlang::Lexing::TokenType::IF:       return "if";
        case Bardlang::Lexing::TokenType::ELSE:     return "else";
        case Bardlang::Lexing::TokenType::WHILE:    return "while";
        case Bardlang::Lexing::TokenType::FOR:      return "for";
        case Bardlang::Lexing::TokenType::CONTINUE: return "continue";
        case Bardlang::Lexing::TokenType::BREAK:    return "break";
        case Bardlang::Lexing::TokenType::SCENE:    return "scene";

        // Dynamic tokens:
        case Bardlang::Lexing::TokenType::SYMBOL:          return "symbol";
        case Bardlang::Lexing::TokenType::INTEGER_LITERAL: return "integer_literal";
        case Bardlang::Lexing::TokenType::FLOAT_LITERAL:   return "float_literal";
        case Bardlang::Lexing::TokenType::STRING_LITERAL:  return "string_literal";

        // Misc:
        case Bardlang::Lexing::TokenType::END: return "end";
        default: return "<?>";
    }
}

std::ostream& operator<<(std::ostream& stream, Bardlang::Lexing::TokenType type)
{
    return stream << std::to_string(type);
}

std::ostream& operator<<(std::ostream& stream, const Bardlang::Lexing::Token& token)
{
    return stream << "{ "
                  << token.type << ", "
                  << '"' << token.lexeme << '"'
                  << " } ";
}
