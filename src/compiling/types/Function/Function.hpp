/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Function Type class
*/

#pragma once

#include "../BaseType.hpp"
#include <IR/bytecode.hpp>
#include <vector>
#include <span>


namespace Bardlang::Compiling::Types {
    class Function : public BaseType {
        using Parameter = std::pair<std::unique_ptr<IType>, std::string>;
        static constexpr std::uint64_t DYNAMIC_CHUNK_ID = UINT64_MAX;

        IR::FunctionReference m_CompileTimeFunction;
        std::vector<Parameter> m_Parameters;
        std::unique_ptr<IType> m_ReturnType;

        public:
            Function() noexcept;

            void setCompileFunction(const IR::FunctionReference& fnc) noexcept;
            void addParameter(std::unique_ptr<IType>&& type, std::string&& name);
            void setReturnType(std::unique_ptr<IType>&& type) noexcept;

            inline const IType& returnType() const noexcept { return *m_ReturnType; }
            inline std::span<const Parameter> params() const noexcept { return m_Parameters; }

            inline std::string_view name() const noexcept override { return "function"; }
            inline std::size_t size() const noexcept override { return sizeof(IR::FunctionReference); }

            inline bool isCompileConstant() const noexcept override { return m_CompileTimeFunction.chunk != DYNAMIC_CHUNK_ID; }
            const std::uint8_t* constantValue() const noexcept override { return isCompileConstant() ? reinterpret_cast<const uint8_t*>(&m_CompileTimeFunction) : nullptr; }

            std::unique_ptr<IType> emitInvoke(std::span<const std::unique_ptr<Parsing::Nodes::Node>> args, NodePushFnc pushArg, DataPool& instructions) const noexcept override;

            std::unique_ptr<IType> clone() const override;
    };
}
