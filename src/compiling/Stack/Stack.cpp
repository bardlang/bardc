/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Stack class
*/

#include "Stack.hpp"
#include <Bardlang/exceptions.hpp>


Bardlang::Compiling::Stack::Stack()
    : Stack(0, nullptr)
{

}

Bardlang::Compiling::Stack::Stack(std::uint32_t offset, Stack *parent)
    : m_VariableMap()
    , m_AvailableSlot(offset)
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

    std::uint32_t identifier = m_AvailableSlot++;

    m_VariableMap[name] = identifier;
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
std::uint32_t Bardlang::Compiling::Stack::getVariableId(const std::string& name)
{
    if (m_VariableMap.contains(name))
        return m_VariableMap[name];

    if (!m_Parent)
        throw Exceptions::UndeclaredVariableException(name);

    return m_Parent->getVariableId(name);
}
