/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** ASTPrinter utility
*/

#include "ASTPrinter.hpp"
#include <Bardlang/parsing.hpp>
#include <iomanip>


Bardlang::Parsing::Passes::ASTPrinter::ASTPrinter(std::ostream& stream)
    : m_Depth(0)
    , m_Stream(stream)
{

}
