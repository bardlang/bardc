/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** CompileError
*/

#include "CompileError.hpp"

Bardlang::Exceptions::CompileError::CompileError(std::string_view msg)
    : RecoverableError(msg)
{

}
