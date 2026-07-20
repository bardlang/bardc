/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** ErrorContainer class
*/

#include "ErrorContainer.hpp"


Bardlang::Utils::ErrorContainer::ErrorContainer() noexcept
    : m_Errors()
    , m_Warnings()
{

}

void Bardlang::Utils::ErrorContainer::emitError(const std::exception& err)
{
    emitError(err.what());
}

void Bardlang::Utils::ErrorContainer::emitError(std::string_view msg)
{
    m_Errors.emplace_back(msg);
}

void Bardlang::Utils::ErrorContainer::emitWarning(std::string_view msg)
{
   m_Warnings.emplace_back(msg);
}

void Bardlang::Utils::ErrorContainer::print(std::ostream& output)
{
    // Errors will usually create
    // cascading warnings that don't
    // help the user. To fix this,
    // we hide all warnings if there
    // are any errors.
    if (!m_Errors.empty())
        m_Warnings.clear();

    for (const auto& error : m_Errors)
        output << error << '\n';
    for (const auto& warning : m_Warnings)
        output << warning << '\n';

    m_Errors.clear();
    m_Warnings.clear();

    output << std::flush;
}
