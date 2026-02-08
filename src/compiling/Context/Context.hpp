/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Header file for
** Context class
*/

#pragma once

#include "../../utils/TmpFile/TmpFile.hpp"
#include "../../utils/IndexedSet.hpp"
#include "../../utils/PtrLess.hpp"
#include "../values/StringValue/StringValue.hpp"
#include "../values/FixedValue.hpp"
#include "../values/IValue.hpp"
#include "../Stack/Stack.hpp"
#include <cstdint>
#include <ios>
#include <ostream>
#include <memory>
#include <deque>


namespace Bardlang::Compiling {
    class Context {
        using ValueSet = Utils::IndexedSet<
            std::unique_ptr<Values::IValue>,
            Utils::PtrLess<Values::IValue>
        >;

        ValueSet m_Constants;
        std::deque<Stack> m_Stack;
        Utils::TmpFile m_OutputStream;

        public:
            Context();

            inline const ValueSet& constants() const { return m_Constants; }

            inline ValueSet::size_type addConstant(std::string_view value) { return m_Constants.insert(Values::makeValue(value)); }
            inline ValueSet::size_type addConstant(std::int64_t value) { return m_Constants.insert(Values::makeValue(value)); }
            inline ValueSet::size_type addConstant(double value) { return m_Constants.insert(Values::makeValue(value)); }
            inline ValueSet::size_type addConstant(char value) { return m_Constants.insert(Values::makeValue(value)); }
            inline ValueSet::size_type addConstant(bool value) { return m_Constants.insert(Values::makeValue(value)); }

            void pushStack();
            inline void popStack() { m_Stack.pop_back(); }
            inline Stack& stack() { return m_Stack.back(); }

            inline std::size_t getPosition() { return m_OutputStream.tellp(); };

            template <typename T>
            void write(const T& byte)
            {
                m_OutputStream.write(reinterpret_cast<const char *>(&byte), sizeof(T));
            }

            template <typename T>
            void writeAt(const T& byte, std::size_t pos)
            {
                m_OutputStream.seekp(pos);
                write(byte);
                m_OutputStream.seekp(0, std::ios_base::end);
            }

            void writeResult(std::ostream& output);

        private:
            inline IR::Header generateHeader() const { return IR::Header(m_Constants.size()); }

            void writeHeader(std::ostream& output) const;
            void writeInstructions(std::ostream& output);
    };
}
