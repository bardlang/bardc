/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Stack class
*/

#include "Stack.hpp"
#include <Bardlang/exceptions.hpp>
#include <Bardlang/lexing.hpp>
#include <IR/bytecode.hpp>
#include <stdexcept>


std::uint32_t Bardlang::Compiling::Stack::s_VariableID = 0;
std::uint32_t Bardlang::Compiling::Stack::s_TypeID = static_cast<std::uint32_t>(IR::BuiltinType::COUNT);


Bardlang::Compiling::Stack::Stack()
    : Stack(nullptr)
{
    // Load default types:
    m_TypeMap["string"] = static_cast<std::uint32_t>(IR::BuiltinType::STRING);
    m_TypeMap["float"] = static_cast<std::uint32_t>(IR::BuiltinType::FLOAT);
    m_TypeMap["char"] = static_cast<std::uint32_t>(IR::BuiltinType::CHAR);
    m_TypeMap["bool"] = static_cast<std::uint32_t>(IR::BuiltinType::BOOL);
    m_TypeMap["int"] = static_cast<std::uint32_t>(IR::BuiltinType::INTEGER);
}

Bardlang::Compiling::Stack::Stack(Stack *parent)
    : m_VariableMap()
    , m_TypeMap()
    , m_Parent(parent)
{

}

/**
 * Declares a variable in the current
 * stack, or throws an error if the
 * specified variable is already declared
 * in the current stack.
 *
 * After the variable is declared,
 * the identifier (i.e. the value used to
 * represent the value) is returned.
 */
std::uint32_t Bardlang::Compiling::Stack::declareVariable(const std::string &name)
{
    // Don't check parent to allow for shadowing
    if (m_VariableMap.contains(name))
        throw Exceptions::DoubleDeclaredVariableException(name);

    std::uint32_t identifier = s_VariableID++;

    m_VariableMap[name] = identifier;
    return identifier;
}

/**
 * Defines a type in the current
 * stack, or throws an error if the
 * specified type is already defined
 * in the current stack.
 *
 * After the type is defined,
 * the identifier (i.e. the value used to
 * represent the type) is returned.
 */
std::uint32_t Bardlang::Compiling::Stack::defineType(const std::string &name)
{
    // Don't check parent to allow for shadowing
    if (m_VariableMap.contains(name))
        throw Exceptions::DoubleDeclaredVariableException(name);  // TODO: update

    std::uint32_t identifier = s_TypeID++;

    m_TypeMap[name] = identifier;
    return identifier;
}

/**
 * Recursively retrieves the identifier associated
 * to the given variable.
 *
 * If the variable isn't declared in this stack,
 * or any of the parent's stacks, an exception
 * is thrown.
 */
std::uint32_t Bardlang::Compiling::Stack::getVariableId(const Lexing::Token& name) const
{
    try {
        return m_VariableMap.at(name.lexeme);
    } catch (std::out_of_range& err) {
        if (!m_Parent)
            throw Exceptions::UndeclaredVariableException(name);

        return m_Parent->getVariableId(name);
    }
}

/**
 * Recursively retrieves the type associated
 * to the given name.
 *
 * If the type isn't defined in this stack,
 * or any of the parent's stacks, an exception
 * is thrown.
 */
std::uint32_t Bardlang::Compiling::Stack::getTypeId(const Lexing::Token& type) const
{
    try {
        return m_TypeMap.at(type.lexeme);
    } catch (std::out_of_range& err) {
        if (!m_Parent)
            throw Exceptions::UnknownTypeException(type);

        return m_Parent->getTypeId(type);
    }
}
