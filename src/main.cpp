/*
** EPITECH PROJECT, 2026
** Bardlang-compiler
** File description:
** Program Entry
*/

#include <Bardlang.hpp>
#include <string_view>
#include <iostream>
#include <fstream>


void run(int argc, char *argv[])
{
    if (argc != 2) {
        throw std::runtime_error("invalid argument count");
    }

    std::ifstream file(argv[1]);
    Bardlang::Lexing::Lexer lexer(file);

    Bardlang::Lexing::Token token = lexer.getToken();
    while (token.type != Bardlang::Lexing::TokenType::END) {
        std::cout << token << std::endl;
        token = lexer.getToken();
    }
}

std::string_view basename(std::string_view path)
{
    std::size_t pos = path.rfind('/');

    return pos != std::string_view::npos
        ? path.substr(pos + 1)
        : path;
}

/**
 * Program Entry
 */
int main(int argc, char *argv[])
{
    try {
        run(argc, argv);
    } catch (const std::exception& err) {
        std::cerr << basename(argv[0]) << ": "
                  << err.what()
                  << std::endl;

        return 84;
    }
}
