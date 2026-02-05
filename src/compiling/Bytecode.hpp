/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Bytecode format utils
*/

#pragma once

#include <cstdint>


namespace Bardlang::Compiling::Bytecode {
    const std::uint32_t MAGIC_NUMBER = *(std::uint32_t *)"BARD";
    const std::uint32_t LANGUAGE_VERSION = 1;

    enum class GraphicsLib {
        DEFAULT = 0,
    };

    enum class ConstantType {
        VARIABLE_LENGTH,
        INTEGER,
        FLOAT,
        CHAR,
        BOOL,
    };

    enum class VariableLengthConstantType {
        STRING,
    };

    enum class OpCode {
        RETURN,
        LOAD_CONST,
        LOAD_CONST_LONG,
    };

    struct VariableLengthConstant {
        VariableLengthConstantType type;
        std::size_t size;  // in bytes
        // Note: must be followed by <size> bytes of data.
    };

    template <typename T>
    struct Constant {
        ConstantType type;
        T data;
    };

    struct Header {
        std::uint32_t magic;
        std::uint32_t version;
        GraphicsLib lib;
        std::size_t constantSize;

        Header()
            : magic(MAGIC_NUMBER)
            , version(LANGUAGE_VERSION)
            , lib(GraphicsLib::DEFAULT)
            , constantSize(0)
        {}
    };
}
