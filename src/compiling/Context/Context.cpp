/*
** EPITECH PROJECT, 2026
** Project - Bardlang
** File description:
** Implementation for
** Compiler Context class
*/

#include "Context.hpp"
#include <Bardlang/compiling/types.hpp>
#include <Bardlang/exceptions.hpp>
#include <IR/bytecode.hpp>


Bardlang::Compiling::Context::Context(Utils::ErrorContainer& container)
    : m_Header{
        .magic = IR::MAGIC_NUMBER,
        .version = IR::LANGUAGE_VERSION,
        .chunk_count = 0,
        .stack_size = DEFAULT_STACK_SIZE,
    }
    , m_Functions()
    , m_Chunks()
    , m_CurrentChunk(nullptr)
    , errors(container)
    , types()
{
    loadDefaultTypes();

    // Ensure there is always at least
    // one chunk / function (main)
    newFunctionUnsafe("main", std::make_unique<Types::Int32>(), {});
}

/**
 * Retrieves a function by name
 * (in the form of a token).
 *
 * If no function with the given
 * name exists, an UnknownSymbolException
 * is thrown instead.
 */
auto Bardlang::Compiling::Context::getFunction(const Lexing::Token& name) const -> const Function&
{
    auto it = m_Functions.find(name.lexeme);
    if (it == m_Functions.end())
        throw Exceptions::UnknownSymbolException(name);

    return it->second;
}

/**
 * Retrieves a reference to the variable
 * of the given name.
 *
 * The variable is looked for in the current
 * chunk, and if not present, it is looked up
 * in the global scope.
 *
 * If no variable with the given name exists,
 * an exception is thrown instead.
 */
auto Bardlang::Compiling::Context::getVariable(const Lexing::Token& name) const -> VariableRef
{
    auto variable = currentChunk().getVariable(name.lexeme);
    if (variable)
        return *variable;

    auto it = m_Functions.find(name.lexeme);
    if (it == m_Functions.end())
        throw Exceptions::UnknownSymbolException(name);

    return VariableRef{ it->second, VariableRef::NO_ID };
}

/**
 * See documentation on `getVariable(const Lexing::Token&)`
 * for more information.
 */
auto Bardlang::Compiling::Context::getVariable(const std::string& name) const -> VariableRef
{
    auto variable = currentChunk().getVariable(name);
    if (variable)
        return *variable;

    auto it = m_Functions.find(name);
    if (it == m_Functions.end())
        throw Exceptions::CompilerException(name);

    return VariableRef{ it->second, VariableRef::NO_ID };
}

bool Bardlang::Compiling::Context::variableExists(const std::string& name) const
{
    auto variable = currentChunk().getVariable(name);
    if (variable)
        return true;

    auto it = m_Functions.find(name);
    return it != m_Functions.end();
}

void Bardlang::Compiling::Context::newFunction(std::string_view name, std::unique_ptr<IType>&& returnType, std::vector<Function::Parameter>&& params)
{
    if (name == "main") {
        if (!dynamic_cast<Types::Int32*>(returnType.get()))
            throw Exceptions::CompilerException("main function must return int32");

        if (!params.empty())
            throw Exceptions::CompilerException("main function may not take any parameters");

        m_CurrentChunk = &m_Chunks[0];
        return;
    }

    return newFunctionUnsafe(name, std::move(returnType), std::move(params));
}

/**
 * Writes the bytecode the context
 * generated into the given output
 * stream.
 */
void Bardlang::Compiling::Context::write(std::ostream& output) const
{
    output.write(reinterpret_cast<const char*>(&m_Header), sizeof(IR::Header));

    for (auto& chunk : m_Chunks) {
        chunk.write(output);
    }
}

void Bardlang::Compiling::Context::newFunctionUnsafe(std::string_view name, std::unique_ptr<IType>&& returnType, std::vector<Function::Parameter>&& params)
{
    std::size_t chunkId = m_Chunks.size();

    // Create a new chunk for the function
    auto& newChunk = m_Chunks.emplace_back();
    m_CurrentChunk = &newChunk;

    // Save compiler-relevant function info
    Function fnc = Function::Builder()
        .setChunkID(chunkId)
        .setReturnType(std::move(returnType))
        .setParameters(std::move(params))
        .build();

    m_Functions.emplace(std::string(name), std::move(fnc));
    m_Header.chunk_count = m_Chunks.size();
}

void Bardlang::Compiling::Context::loadDefaultTypes()
{
    types.registerType<Types::Bool>();
    types.registerType<Types::Char>();
    types.registerType<Types::Float32>();
    types.registerType<Types::Float64>();
    types.registerType<Types::Int32>();
    types.registerType<Types::Int64>();
    types.registerType<Types::Uint32>();
    types.registerType<Types::Uint64>();
    types.registerType<Types::Void>();
    // types["string"]  = BLString{};
}
