/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** TransformType pass
*/

#pragma once

#include "../EmptyRawPass.hpp"
#include <Bardlang/utils.hpp>


namespace Bardlang::Parsing::Passes {
    namespace Impl {
        struct TransformTypeError : Exceptions::Exception {
            TransformTypeError()
                : Exception("visiting unsupported node type")
            {}
        };

        using TransformTypeDefault = Utils::ThrowDefaultValue<std::unique_ptr<Types::IType>, TransformTypeError>;
    }

    /**
     * Parsing pass responsible for
     * retrieving the IType for a given
     * node. This pass is not a traditional
     * "pass", in the sense that it will only
     * traverse a "type tree" (i.e. a tree only
     * composed of Raw::Type, Raw::PointerType,
     * etc... nodes).
     */
    class TransformType : public EmptyRawPass<std::unique_ptr<Types::IType>, Impl::TransformTypeDefault> {
        const Utils::TypeMap& m_Types;
        Utils::TypeMap::ScopeID m_Scope;

        public:
            TransformType(const Utils::TypeMap& types, Utils::TypeMap::ScopeID scope);

            using EmptyRawPass::operator();

            std::unique_ptr<Types::IType> operator()(Nodes::Raw::Type& node);
            std::unique_ptr<Types::IType> operator()(Nodes::Raw::PointerType& node);
    };
}
