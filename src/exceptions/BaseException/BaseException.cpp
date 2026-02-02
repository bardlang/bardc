/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** BaseException class
*/

#include "BaseException.hpp"


Bardlang::Exceptions::BaseException::BaseException(std::string_view msg)
    : m_Message(msg)
{

}
