/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Bardlang's Functions
*/

#pragma once

#include "../types/ICallableType.hpp"
#include <Bardlang/lexing.hpp>
#include <memory>
#include <vector>
#include <span>


namespace Bardlang::Compiling {
    class Function {
        public:
            class Builder;

            struct Parameter {
                std::unique_ptr<IType> type;
                Lexing::Token name;
            };

        private:
            std::size_t m_ChunkID;
            std::vector<Parameter> m_Parameters;
            std::unique_ptr<ICallableType> m_Type;

        private:
            Function();
        
        public:
            Function(Function&& fnc) = default;

            inline const IType& returnType() const noexcept { return m_Type->returnType(); }
            inline std::span<const Parameter> parameters() const noexcept { return m_Parameters; }
            inline std::size_t chunk() const noexcept { return m_ChunkID; }

            inline operator const ICallableType&() const { return *m_Type; }
    };

    class Function::Builder {
        Function m_PartialFnc;
        std::unique_ptr<IType> m_ReturnType;

        public:
            Builder();

            Builder&& setChunkID(std::size_t id) &&;
            Builder&& setReturnType(std::unique_ptr<IType>&& type) &&;
            Builder&& addParameter(std::unique_ptr<IType>&& type, Lexing::Token name) &&;
            Builder&& setParameters(std::vector<Parameter>&& params) &&;

            Function build() &&;
    };
}
