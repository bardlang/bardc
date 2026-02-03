/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** IVisitable interface
*/

#pragma once

#include <string>


namespace Bardlang::Compiling {
    class IVisitable {
        public:
            virtual ~IVisitable() = default;

            virtual std::string name() const = 0;
            friend void visit(const IVisitable &toVisit);

        private:
            virtual void visit() const = 0;
    };

    // TODO: update signature
    void visit(const IVisitable& toVisit);
}
