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
#include <iomanip>


class NodePrinter {
    unsigned int m_Depth = 0;

    public:
        NodePrinter() = default;

        void operator()(const Bardlang::Parsing::Nodes::ContainerNode& node) {
            std::cout << std::string(m_Depth, ' ')
                      << "Container:\n";

            m_Depth += 2;

            for (const auto& subNode : node) {
                std::visit(*this, *subNode);
            }

            m_Depth -= 2;
        }

        void operator()(const Bardlang::Parsing::Nodes::StringLiteralNode& node) {
            std::cout << std::string(m_Depth, ' ') << "String: "
                      << std::quoted(node.value())
                      << "\n";
        }

        void operator()(const Bardlang::Parsing::Nodes::VariableAssignmentNode& node) {
            std::string indent = std::string(m_Depth, ' ');

            std::cout << indent << "Var Assign:\n"
                      << indent << "  " << "type: " << std::quoted(node.getType().lexeme) << "\n"
                      << indent << "  " << "name: " << std::quoted(node.getIdentifier().lexeme) << "\n";

            if (!node.getInitValue())
                return;

            std::cout << indent << "  " << "value:\n";
            m_Depth += 4;
            std::visit(*this, *node.getInitValue());
            m_Depth -= 4;
        }
};

void run(int argc, char *argv[])
{
    if (argc != 2) {
        throw std::runtime_error("invalid argument count");
    }

    std::ifstream input(argv[1]);
    Bardlang::Parsing::Parser parser(input);

    auto ast = parser.parse();

    std::visit(NodePrinter(), *ast);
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
