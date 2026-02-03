/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** IVisitable utils
*/

#include "IVisitable.hpp"
#include <iostream>


/**
 * Dynamically visits the given node,
 * providing additional debug info when
 * required.
 */
void Bardlang::Compiling::visit(const IVisitable& toVisit)
{
    std::cerr << "visiting " << toVisit.name() << "..." << std::endl;

    toVisit.visit();

    std::cerr << "finished visiting" << toVisit.name() << std::endl;
}
