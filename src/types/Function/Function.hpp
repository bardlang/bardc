/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Function type
*/

#pragma once

#include "../BaseIntegralType/BaseIntegralType.hpp"
#include <vector>


namespace Bardlang::Types {
    class Function : public BaseIntegralType {
        std::unique_ptr<IType> m_ReturnType;
        std::vector<std::unique_ptr<IType>> m_Parameters;
        std::string m_Name;

        public:
            Function(std::unique_ptr<IType>&& returnType);

            void addParameter(std::unique_ptr<IType>&& param);

            inline std::string_view name() const noexcept override { return m_Name; }
            inline std::size_t size() const noexcept override      { return 8; }

            inline bool isSigned() const noexcept override { return false; }

            // dereferencing a function just yields itself
            inline std::unique_ptr<IType> supportsDeref() const override { return clone(); }

            inline std::unique_ptr<IType> supportsInvoke() const override { return m_ReturnType->clone(); }
            inline std::span<const std::unique_ptr<IType>> invokeParams() const override { return m_Parameters; }

            std::unique_ptr<IType> clone() const override;
    };
}
