/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Parser class
*/

#pragma once

#include "../nodes/Node.hpp"
#include <Bardlang/lexing.hpp>
#include <functional>
#include <istream>


namespace Bardlang::Parsing {
    class Parser {
        Lexing::Lexer m_Lexer;
        Lexing::Token m_Current;
        Lexing::Token m_Next;

        public:
            Parser(std::istream& input);

            Nodes::NodePtr parse();

            inline bool eof() const { return m_Current.type == Lexing::TokenType::END; }

        private:
            // Grammar:
            Nodes::NodePtr parseProgram();
            Nodes::NodePtr parseStatement();
            Nodes::NodePtr parseStatementBlock();
            Nodes::NodePtr parseExpression();
            Nodes::NodePtr parseComparisonOperation();
            Nodes::NodePtr parseBooleanOperation();
            Nodes::NodePtr parseTerm();
            Nodes::NodePtr parseFactor();
            Nodes::NodePtr parseUnaryOperation();
            Nodes::NodePtr parseAtom();
            Nodes::NodePtr parseSubAtom();

            // Implementation:
            Nodes::NodePtr parseStatementGroup(Lexing::TokenType endCondition);
            Nodes::NodePtr parseBinaryOperation(std::function<Nodes::NodePtr()> parseOperand, const std::vector<Lexing::TokenType>& allowedOps);
            Nodes::NodePtr parseVariableAssignment();

            // Parser state manip:
            void advance();

            inline bool match(Lexing::TokenType expected) const { return m_Current.type == expected; }
            inline bool matchNext(Lexing::TokenType expected) const { return m_Next.type == expected; }
            bool matchAny(const std::vector<Lexing::TokenType>& expectedTypes) const;

            void matchErr(Lexing::TokenType expected);

            void skipSemicolons();

            template<typename T>
            Nodes::NodePtr makeSubAtom()
            {
                Nodes::NodePtr ptr = Nodes::makeNodePtr<T>(m_Current);
                advance();

                return ptr;
            }
    };
}
