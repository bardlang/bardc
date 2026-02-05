/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** StringValue class
*/

#include "StringValue.hpp"


Bardlang::Compiling::Values::StringValue::StringValue(std::string_view value)
    : m_Value(value)
{

}

/**
 * Writes the constant data of the string
 * constant into the given stream.
 */
void Bardlang::Compiling::Values::StringValue::write(std::ostream &stream) const
{
    Constant value = toConst();
    stream.write((const char *)&value, sizeof(Constant));

    // Note: don't include the null byte. The size of the string
    // is already written in the stream, so a null byte is redundant
    stream.write(m_Value.data(), m_Value.length() * sizeof(char));
}

/**
 * Creates a bytecode constant from the
 * current state of StringValue.
 */
Bardlang::Compiling::Values::StringValue::Constant Bardlang::Compiling::Values::StringValue::toConst() const
{
    return {
        Bytecode::ConstantType::VARIABLE_LENGTH,
        {
            Bytecode::VariableLengthConstantType::STRING,
            m_Value.length()
        }
    };
}
