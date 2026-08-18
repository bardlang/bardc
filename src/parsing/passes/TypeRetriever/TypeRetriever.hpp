/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TypeRetriever class
*/

#pragma once

#include "../EmptyPass.hpp"


namespace Bardlang::Parsing::Passes {
    class TypeRetriever : public EmptyPass<std::unique_ptr<Nodes::Raw::Node>> {
        using DefaultPass = EmptyPass<std::unique_ptr<Nodes::Raw::Node>>;

        public:
            using DefaultPass::operator();

            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::Type& node);
            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::PointerType& node);

            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::Int32Literal& node);
            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::Float32Literal& node);
            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::StringLiteral& node);

            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::VariableAccess& node);
            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::FunctionCall& node);
            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::BinaryOperation& node);
            std::unique_ptr<Nodes::Raw::Node> operator()(Nodes::Raw::UnaryOperation& node);

        private:
            std::unique_ptr<Nodes::Raw::Node> makeTypeNode(std::string_view type);

            static bool canConvert(const Nodes::Raw::Node& from, const Nodes::Raw::Node& to);
            static bool canConvertType(const Nodes::Raw::Type& from, const Nodes::Raw::Node& to);
            static bool canConvertPointer(const Nodes::Raw::PointerType& from, const Nodes::Raw::Node& to);
    };
}
