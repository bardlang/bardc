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
#include <memory>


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
                stream.write((const char *)&m_Value, sizeof(Constant));
            }

            inline bool operator<(const IValue& other) const override
            {
                return hash() < other.hash();
            }

            inline std::size_t hash() const override
            {
                std::string_view bytes(
                    reinterpret_cast<const char *>(&m_Value),
                    sizeof(Constant)
                );

                return std::hash<std::string_view>{}(bytes);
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

    inline std::unique_ptr<IValue> makeValue(std::int64_t value) { return std::make_unique<IntegerValue>(value); }
    inline std::unique_ptr<IValue> makeValue(double value) { return std::make_unique<FloatValue>(value); }
    inline std::unique_ptr<IValue> makeValue(char value) { return std::make_unique<CharValue>(value); }
    inline std::unique_ptr<IValue> makeValue(bool value) { return std::make_unique<BoolValue>(value); }
}
