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


namespace Bardlang::Utils {
    class ErrorContainer;
}

namespace Bardlang::Parsing {
    class Parser {
        static constexpr std::size_t LOOKAHEAD = 2;

        Lexing::ITokenStream* m_TokenStream;
        Lexing::Token m_Current;
        std::array<Lexing::Token, LOOKAHEAD> m_Lookahead;  // note: lookahead must be >0
        Utils::ErrorContainer& m_Errors;

        public:
            Parser(Lexing::ITokenStream& input, Utils::ErrorContainer& errors);

            inline Lexing::ITokenStream& input() noexcept { return *m_TokenStream; }
            inline const Lexing::ITokenStream& input() const noexcept { return *m_TokenStream; }
            inline void setInput(Lexing::ITokenStream& newInput) noexcept { m_TokenStream = &newInput; }

            Nodes::NodePtr parse();

            inline bool eof() const { return m_Current.type == Lexing::TokenType::END; }

        private:
            // Passes:
            void applyTypePass(Nodes::NodePtr& node);
            void applyAmbiguityResolverPass(Nodes::NodePtr& node);

            // Grammar:
            Nodes::NodePtr parseProgram();
            Nodes::NodePtr parseStatement();
            Nodes::NodePtr parseExpression();
            Nodes::NodePtr parseComparisonOperation();
            Nodes::NodePtr parseBooleanOperation();
            Nodes::NodePtr parseTerm();
            Nodes::NodePtr parseFactor();
            Nodes::NodePtr parseUnaryOperation();
            Nodes::NodePtr parseAtom();
            Nodes::NodePtr parseAtom(Nodes::NodePtr&& atom);
            Nodes::NodePtr parseSubAtom();

            // Implementation:
            Nodes::NodePtr parseType();
            Nodes::NodePtr parseAmbiguousDeclaration();
            Nodes::NodePtr parseStatementGroup(Lexing::TokenType endCondition);
            Nodes::NodePtr parseBinaryOperation(std::function<Nodes::NodePtr()> parseOperand, const std::vector<Lexing::TokenType>& allowedOps);
            Nodes::NodePtr parseVariableAssignment();
            Nodes::NodePtr parseVariableDeclaration();
            Nodes::NodePtr parseFunctionDefinition();
            Nodes::NodePtr parseFunctionCall(Nodes::NodePtr&& node);

            // Parser state manip:
            void advance();
            void advanceUnsafe();

            void skipToNextStatement();
            void skipLookaheadToNextStatement();

            bool match(std::size_t lookahead, Lexing::TokenType expected) const;
            inline bool match(Lexing::TokenType expected) const { return match(0, expected); }
            inline bool matchNext(Lexing::TokenType expected) const { return match(1, expected); }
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

            friend class Nodes::AmbiguousSymbolStatementNode;
    };
}
