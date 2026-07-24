/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** ErrorContainer class
*/

#include "ErrorContainer.hpp"
#include <Bardlang/exceptions.hpp>
#include <exception>


Bardlang::Utils::ErrorContainer::ErrorContainer() noexcept
    : m_Errors()
    , m_Warnings()
{

}

void Bardlang::Utils::ErrorContainer::print(std::ostream& output)
{
    for (auto& warning : m_Warnings)
        printException(output, std::move(warning));
    for (auto& error : m_Errors)
        printException(output, std::move(error));

    m_Errors.clear();
    m_Warnings.clear();

    output << std::flush;
}

void Bardlang::Utils::ErrorContainer::printException(std::ostream& output, std::exception_ptr&& err, bool isWarning)
{
    try {
        std::rethrow_exception(err);
    } catch (const Exceptions::Exception& err) {
        output << (isWarning ? "warning: " : "\033[1;31merror: ") << err.what() << "\033[0m" << '\n';

        const auto& source = err.source();
        if (!source || !m_Source)
            return;

        if (isWarning)
            err.source()->printWarning(*m_Source, output);
        else
            err.source()->printError(*m_Source, output);

    } catch (const std::exception& err) {
        output << err.what() << '\n';
    }
}

void Bardlang::Utils::ErrorContainer::saveException(std::vector<std::exception_ptr>& container)
{
    container.emplace_back(std::current_exception());
}
