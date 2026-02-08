/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** TmpFile class
*/

#include "TmpFile.hpp"
#include <filesystem>
#include <cstdio>


Bardlang::Utils::TmpFile::TmpFile()
    : std::fstream()
    , m_Path(generatePath())
{
    open(m_Path, std::ios::out | std::ios::in | std::ios::trunc);
}

Bardlang::Utils::TmpFile::~TmpFile()
{
    close();
    std::remove(m_Path.c_str());
}

std::string Bardlang::Utils::TmpFile::generatePath()
{
    static unsigned int suffixNb = 10000;

    std::filesystem::path path =
        std::filesystem::is_directory("/tmp")
        ? "/tmp"
        : "";

    path /= std::string(".tmp_file_") + std::to_string(suffixNb);
    suffixNb++;

    return path;
}
