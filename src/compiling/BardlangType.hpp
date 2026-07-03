/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** BardlangType variant
*/

#pragma once

#include <variant>


namespace Bardlang::Compiling {
    enum BardlangTypeIndex {
        BLTI_NONE = 0,
        BLTI_BOOL,
        BLTI_CHAR,
        BLTI_UINT32,
        BLTI_INT32,
        BLTI_UINT64,
        BLTI_INT64,
        BLTI_FLOAT32,
        BLTI_FLOAT64,
        BLTI_STRING,
    };

    struct BLNone    {};
    struct BLBool    {};
    struct BLChar    {};
    struct BLUint32  {};
    struct BLInt32   {};
    struct BLUint64  {};
    struct BLInt64   {};
    struct BLFloat32 {};
    struct BLFloat64 {};
    struct BLString  {};

    // ... more to come (including custom types)!

    using BardlangType = std::variant<BLNone,
                                      BLBool,
                                      BLChar,
                                      BLUint32,
                                      BLInt32,
                                      BLUint64,
                                      BLInt64,
                                      BLFloat32,
                                      BLFloat64,
                                      BLString>;

    constexpr BardlangType blTypeFromIndex(BardlangTypeIndex index)
    {
        switch (index) {
            case BardlangTypeIndex::BLTI_BOOL:    return BLBool{};
            case BardlangTypeIndex::BLTI_CHAR:    return BLChar{};
            case BardlangTypeIndex::BLTI_UINT32:  return BLUint32{};
            case BardlangTypeIndex::BLTI_INT32:   return BLInt32{};
            case BardlangTypeIndex::BLTI_UINT64:  return BLUint64{};
            case BardlangTypeIndex::BLTI_INT64:   return BLInt64{};
            case BardlangTypeIndex::BLTI_FLOAT32: return BLFloat32{};
            case BardlangTypeIndex::BLTI_FLOAT64: return BLFloat64{};
            case BardlangTypeIndex::BLTI_STRING:  return BLString{};
            default: return BLNone{};
        }
    }
}
