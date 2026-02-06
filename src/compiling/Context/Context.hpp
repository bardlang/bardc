/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Context class
*/

#pragma once

#include "../../utils/PtrLess.hpp"
#include "../values/StringValue/StringValue.hpp"
#include "../values/FixedValue.hpp"
#include "../values/IValue.hpp"
#include <cstdint>
#include <ostream>
#include <memory>
#include <set>


namespace Bardlang::Compiling {
    class Context {
        using ValueSet = std::set<
            std::unique_ptr<Values::IValue>,
            Utils::PtrLess<Values::IValue>
        >;

        ValueSet m_Constants;
        std::ostream& m_OutputStream;

        public:
            Context(std::ostream& output);

            inline const ValueSet& constants() const { return m_Constants; }

            inline void addConstant(std::string_view value) { m_Constants.insert(Values::makeValue(value)); }
            inline void addConstant(std::int64_t value) { m_Constants.insert(Values::makeValue(value)); }
            inline void addConstant(double value) { m_Constants.insert(Values::makeValue(value)); }
            inline void addConstant(char value) { m_Constants.insert(Values::makeValue(value)); }
            inline void addConstant(bool value) { m_Constants.insert(Values::makeValue(value)); }

            void writeHeader(std::ostream& output) const;

        private:
            inline Bytecode::Header generateHeader() const { return Bytecode::Header(m_Constants.size()); }
    };
}
