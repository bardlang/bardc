/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Bytecode format utils
*/

#pragma once

#include <cstdint>

/**
 * This header file contains structures and
 * other data types to assist in writing
 * data in the appropriate bytecode format.
 *
 * #pragma pack() is used to pack structures
 * into minimal sizes in order to reduce the
 * final bytecode size to a minimum.
 *
 * The reason a #pragma is used over, say,
 * GCC's [[gnu::packed]] attribute, is due
 * to its portability (supported by MSVC and
 * good compilers like GCC and Clang).
 */
namespace Bardlang::Compiling::Bytecode {

    /* *--------------------------------------------* */
    /* |                                            | */
    /* |                  Constants                 | */
    /* |                                            | */
    /* *--------------------------------------------* */

    /**
     * The magic number used to identifier
     * Bardlang Bytecode.
     * (I know, it's very creative)
     */
    const std::uint32_t MAGIC_NUMBER = *(std::uint32_t *)"BARD";

    /**
     * The language version the compiler
     * is building for (which must change if
     * an update causes the bytecode to change).
     */
    const std::uint32_t LANGUAGE_VERSION = 1;


    /* *--------------------------------------------* */
    /* |                                            | */
    /* |                Enumerations                | */
    /* |                                            | */
    /* *--------------------------------------------* */

    /**
     * The type of a constant value from the
     * constants section of the header.
     *
     * Variable length constants (such as strings)
     * are kept
     */
    enum class ConstantType: std::uint8_t {
        VARIABLE_LENGTH,
        INTEGER,
        FLOAT,
        CHAR,
        BOOL,
    };

    /**
     * Pretty much ConstantType for
     * variable length constants.
     */
    enum class VariableLengthConstantType: std::uint8_t {
        STRING,
    };

    /**
     * Codes for the supported virtual
     * machine instructions.
     */
    enum class OpCode: std::uint8_t {
        NO_OP = 0,

        RETURN,
        LOAD_CONST,
        LOAD_CONST_LONG,

        // Arithmetic:
        ADD,
        SUB,
        MUL,
        DIV,
        MOD,
    };


    /* *--------------------------------------------* */
    /* |                                            | */
    /* |                 Structures                 | */
    /* |                                            | */
    /* *--------------------------------------------* */

    #pragma pack(push, 1)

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
        std::uint64_t constantCount;
        // Note: must be followed by <constantCount> constants

        Header(std::uint64_t count = 0)
            : magic(MAGIC_NUMBER)
            , version(LANGUAGE_VERSION)
            , constantCount(count)
        {}
    };

    #pragma pack(pop)
}
