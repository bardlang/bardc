/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** FunctionRef Type class
*/

#pragma once

#include "../BaseCallableType.hpp"
#include <IR/bytecode.hpp>
#include <vector>
#include <span>


namespace Bardlang::Compiling::Types {
    class FunctionRef : public BaseCallableType {
        std::vector<std::unique_ptr<IType>> m_Parameters;
        std::unique_ptr<IType> m_ReturnType;
        std::string m_TypeName;

        public:
            FunctionRef(std::unique_ptr<IType>&& ret, std::vector<std::unique_ptr<IType>>&& params) noexcept;

            inline std::span<const std::unique_ptr<IType>> params() const noexcept override { return m_Parameters; }
            inline const IType& returnType() const noexcept override { return *m_ReturnType; }

            inline std::string_view name() const noexcept override { return m_TypeName; }
            inline std::size_t size() const noexcept override { return sizeof(std::uint64_t); }

            inline bool isCompileConstant() const noexcept override { return false; }
            const std::uint8_t* constantValue() const noexcept override { return nullptr; }

            std::unique_ptr<IType> clone() const override;
    };
}
