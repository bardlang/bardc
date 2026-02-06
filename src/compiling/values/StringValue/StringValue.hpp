/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** StringValue class
*/

#pragma once

#include "../IValue.hpp"
#include "../../Bytecode.hpp"
#include <set>
#include <string_view>
#include <memory>


namespace Bardlang::Compiling::Values {
    class StringValue : public IValue {
        public:
            using Constant = Bytecode::Constant<Bytecode::VariableLengthConstant>;

        private:
            std::string m_Value;

        public:
            StringValue(std::string_view val);

            void write(std::ostream &stream) const override;

            inline bool operator<(const IValue& other) const override { return hash() < other.hash(); }
            inline std::size_t hash() const override { return std::hash<std::string>{}(m_Value); };

        private:
            Constant toConst() const;
    };

    inline std::unique_ptr<IValue> makeValue(std::string_view value) { return std::make_unique<StringValue>(value); }
}
