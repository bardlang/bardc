/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FixedValue
*/

#pragma once

#include "IValue.hpp"
#include "../Bytecode.hpp"


namespace Bardlang::Compiling::Values {
    template <typename T, Bytecode::ConstantType CT>
    class FixedValue : public IValue {
        using ValueType = T;
        using Constant = Bytecode::Constant<ValueType>;

        Constant m_Value;

        public:
            FixedValue(ValueType value)
                : m_Value(toConst(value))
            {

            }

            static inline Bytecode::ConstantType getConstantType() { return CT; }

            void write(std::ostream &stream) const override
            {
                stream.write(&m_Value, sizeof(Constant));
            }

        private:
            static Bytecode::Constant<ValueType> toConst(ValueType value)
            {
                return {
                    getConstantType(),
                    value,
                };
            }
    };

    using IntegerValue = FixedValue<std::int64_t, Bytecode::ConstantType::INTEGER>;
    using FloatValue = FixedValue<double, Bytecode::ConstantType::FLOAT>;
    using CharValue = FixedValue<unsigned char, Bytecode::ConstantType::CHAR>;
    using BoolValue = FixedValue<bool, Bytecode::ConstantType::BOOL>;
}
