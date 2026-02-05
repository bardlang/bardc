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


namespace Bardlang::Compiling::Values {
    class StringValue : public IValue {
        public:
            using Constant = Bytecode::Constant<Bytecode::VariableLengthConstant>;

        private:
            std::string m_Value;

        public:
            StringValue(std::string_view val);

            void write(std::ostream &stream) const override;

        private:
            Constant toConst() const;
    };
}
