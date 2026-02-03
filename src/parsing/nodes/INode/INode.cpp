/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** INode interface utils
*/

#include "INode.hpp"


/**
 * Displays the representation of the
 * given node in the given stream.
 */
std::ostream& operator<<(std::ostream& stream, const Bardlang::Parsing::INode& node)
{
    return stream << "Node {" << node.name() << "}";
}
