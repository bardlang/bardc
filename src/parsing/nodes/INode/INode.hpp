/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** INode interface
*/

#pragma once

#include "../../../compiler/IVisitable/IVisitable.hpp"
#include <ostream>
#include <string>


namespace Bardlang::Parsing {
    class INode : public Compiling::IVisitable {
        public:
            virtual ~INode() = default;
    };
}

std::ostream& operator<<(std::ostream& stream, const Bardlang::Parsing::INode& node);
