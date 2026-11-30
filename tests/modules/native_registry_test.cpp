#include "hurtip/modules/native_registry.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace hurtip;

namespace
{

void require(bool condition, const std::string& message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

template <typename Action> void expectFailure(Action action, const std::string& message)
{
    try
    {
        action();
    }
    catch (const std::runtime_error&)
    {
        return;
    }

    throw std::runtime_error(message);
}

NativeFunctionRegistry createFunctions()
{
    NativeFunctionRegistry functions;

    functions.emplace(
        "sum", [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
        { return std::get<double>(arguments.at(0)) + std::get<double>(arguments.at(1)); });

    return functions;
}

void testValidRegistration()
{
    NativeRegistry registry;

    registry.registerLibrary("math", createFunctions());

    require(registry.hasLibrary("math"), "Registered library was not found");

    require(registry.findLibrary("math") != nullptr, "Library lookup failed");
}

void testFunctionLookup()
{
    NativeRegistry registry;

    registry.registerLibrary("math", createFunctions());

    const auto* function = registry.findFunction("math", "sum");

    require(function != nullptr, "Function lookup failed");

    const RuntimeValue result = (*function)({2.0, 3.0});

    require(std::get<double>(result) == 5.0, "Native function returned an incorrect result");
}

void testMissingLibrary()
{
    NativeRegistry registry;

    require(!registry.hasLibrary("unknown"), "Unknown library should not exist");

    require(registry.findLibrary("unknown") == nullptr, "Unknown library should return nullptr");

    require(registry.findFunction("unknown", "sum") == nullptr,
            "Unknown library function should return nullptr");
}

void testMissingFunction()
{
    NativeRegistry registry;

    registry.registerLibrary("math", createFunctions());

    require(registry.findFunction("math", "unknown") == nullptr,
            "Unknown function should return nullptr");
}

void testDuplicateLibrary()
{
    NativeRegistry registry;

    registry.registerLibrary("math", createFunctions());

    expectFailure([&]() { registry.registerLibrary("math", createFunctions()); },
                  "Duplicate library was accepted");

    require(registry.findFunction("math", "sum") != nullptr, "Original library was not preserved");
}

void testEmptyLibraryName()
{
    NativeRegistry registry;

    expectFailure([&]() { registry.registerLibrary("", createFunctions()); },
                  "Empty library name was accepted");

    require(!registry.hasLibrary(""), "Invalid library was registered");
}

void testEmptyLibrary()
{
    NativeRegistry registry;

    expectFailure([&]() { registry.registerLibrary("empty", {}); }, "Empty library was accepted");

    require(!registry.hasLibrary("empty"), "Invalid library was registered");
}

void testEmptyFunctionName()
{
    NativeRegistry registry;

    auto functions = createFunctions();

    functions.emplace("", [](const std::vector<RuntimeValue>&) -> RuntimeValue { return 0.0; });

    expectFailure([&]() { registry.registerLibrary("invalid", std::move(functions)); },
                  "Empty function name was accepted");

    require(!registry.hasLibrary("invalid"), "Invalid library was partially registered");
}

void testInvalidFunction()
{
    NativeRegistry registry;

    auto functions = createFunctions();

    functions.emplace("invalid", NativeFunction{});

    expectFailure([&]() { registry.registerLibrary("invalid", std::move(functions)); },
                  "Invalid native function was accepted");

    require(!registry.hasLibrary("invalid"), "Invalid library was partially registered");
}

} // namespace

int main()
{
    try
    {
        testValidRegistration();
        testFunctionLookup();
        testMissingLibrary();
        testMissingFunction();
        testDuplicateLibrary();
        testEmptyLibraryName();
        testEmptyLibrary();
        testEmptyFunctionName();
        testInvalidFunction();

        std::cout << "All NativeRegistry tests passed\n";

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "NativeRegistry test failed: " << error.what() << '\n';

        return 1;
    }
}