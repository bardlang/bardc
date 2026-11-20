/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Parser class
*/

#pragma once

#include <Bardlang/parsing/nodes/variant.hpp>
#include <Bardlang/lexing.hpp>
#include <Bardlang/utils.hpp>
#include <functional>
#include <memory>
#include <vector>


namespace Bardlang::Utils { class ErrorContainer; }

namespace Bardlang::Parsing {
    class Parser {
        using RawNode = std::unique_ptr<Nodes::Raw::Node>;

        static constexpr std::size_t LOOKAHEAD = 2;  // note: lookahead must be >0

        Lexing::ITokenStream* m_TokenStream;
        Lexing::Token m_Current;
        std::array<Lexing::Token, LOOKAHEAD> m_Lookahead;

        Utils::TypeMap m_Types;
        Utils::TypeMap m_Functions;
        Utils::ErrorContainer& m_Errors;

        public:
            Parser(Lexing::ITokenStream& input, Utils::ErrorContainer& errors);

            std::unique_ptr<Nodes::Node> parse();

            inline bool eof() const { return m_Current.type == Lexing::TokenType::END; }

        private:
            // Passes:
            void applyTypeResolverPass(RawNode& ast);
            void applyFunctionResolverPass(RawNode& ast);
            void applyAmbiguityResolverPass(RawNode& ast);
            std::unique_ptr<Nodes::Node> applyNodeProcessingPass(RawNode&& rawAST);

            // Grammar:
            RawNode parseProgram();
            RawNode parseStatement();
            RawNode parseExpression();
            RawNode parseComparisonOperation();
            RawNode parseBooleanOperation();
            RawNode parseTerm();
            RawNode parseFactor();
            RawNode parseUnaryOperation();
            RawNode parseAtom();
            RawNode parseAtom(RawNode&& atom);
            RawNode parseSubAtom();

            // Implementation:
            RawNode parseType();
            RawNode parseAmbiguousDeclaration();
            RawNode parseStatementGroup(Lexing::TokenType endCondition);
            RawNode parseBinaryOperation(std::function<RawNode()> parseOperand, const std::vector<Lexing::TokenType>& allowedOps);
            RawNode parseVariableAssignment();
            RawNode parseVariableDeclaration();
            RawNode parseFunctionDefinition();
            RawNode parseFunctionCall(RawNode&& node);
            RawNode parseReturnStatement();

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
            RawNode makeSubAtom()
            {
                RawNode ptr = Nodes::makeNodePtr<T>(m_Current);
                advance();

                return ptr;
            }

            friend class Nodes::Raw::AmbiguousSymbolStatement;
    };
}
