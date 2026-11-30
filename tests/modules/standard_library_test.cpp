
#include "hurtip/libraries/math.hpp"
#include "hurtip/libraries/standard_library.hpp"
#include "hurtip/libraries/string.hpp"
#include "hurtip/modules/native_registry.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace
{
using namespace hurtip;

void require(bool condition, const std::string& message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

template <typename Callable> void expectRuntimeError(Callable callable, const std::string& message)
{
    try
    {
        callable();
    }
    catch (const std::runtime_error&)
    {
        return;
    }

    throw std::runtime_error(message);
}

RuntimeValue callFunction(const NativeRegistry& registry, const std::string& libraryName,
                          const std::string& functionName,
                          const std::vector<RuntimeValue>& arguments)
{
    const auto* function = registry.findFunction(libraryName, functionName);

    require(function != nullptr, "Function not found: " + libraryName + "." + functionName);

    return (*function)(arguments);
}

void testStandardLibraryRegistration()
{
    NativeRegistry registry;

    registerStandardLibraries(registry);

    require(registry.hasLibrary("math"), "Math library was not registered");

    require(registry.hasLibrary("string"), "String library was not registered");
}

void testMathRegistration()
{
    NativeRegistry registry;

    registerMathLibrary(registry);

    require(registry.hasLibrary("math"), "Math library was not registered");

    require(!registry.hasLibrary("string"), "String library should not be registered");
}

void testStringRegistration()
{
    NativeRegistry registry;

    registerStringLibrary(registry);

    require(registry.hasLibrary("string"), "String library was not registered");

    require(!registry.hasLibrary("math"), "Math library should not be registered");
}

void testFunctionLookup()
{
    NativeRegistry registry;

    registerStandardLibraries(registry);

    require(registry.findFunction("math", "sum") != nullptr, "Math sum function was not found");

    require(registry.findFunction("string", "length") != nullptr,
            "String length function was not found");

    require(registry.findFunction("math", "unknown") == nullptr,
            "Unknown math function should not exist");

    require(registry.findFunction("unknown", "sum") == nullptr, "Unknown library should not exist");
}

void testMathSum()
{
    NativeRegistry registry;

    registerMathLibrary(registry);

    const RuntimeValue result = callFunction(registry, "math", "sum", {2.0, 3.0});

    const auto* value = std::get_if<double>(&result);

    require(value != nullptr && *value == 5.0, "Math sum returned an unexpected result");
}

void testMathPI()
{
    NativeRegistry registry;

    registerMathLibrary(registry);

    const RuntimeValue result = callFunction(registry, "math", "PI", {});

    const auto* value = std::get_if<double>(&result);

    require(value != nullptr && std::fabs(*value - 3.14159265358979323846) < 1e-12,
            "Math PI returned an unexpected result");
}

void testStringLength()
{
    NativeRegistry registry;

    registerStringLibrary(registry);

    const RuntimeValue result = callFunction(registry, "string", "length", {std::string("Hurtip")});

    const auto* value = std::get_if<double>(&result);

    require(value != nullptr && *value == 6.0, "String length returned an unexpected result");
}

void testStringReverse()
{
    NativeRegistry registry;

    registerStringLibrary(registry);

    const RuntimeValue result =
        callFunction(registry, "string", "reverse", {std::string("Hurtip")});

    const auto* value = std::get_if<std::string>(&result);

    require(value != nullptr && *value == "pitruH", "String reverse returned an unexpected result");
}

void testStringToNumber()
{
    NativeRegistry registry;

    registerStringLibrary(registry);

    const RuntimeValue result = callFunction(registry, "string", "toNumber", {std::string("12.5")});

    const auto* value = std::get_if<double>(&result);

    require(value != nullptr && *value == 12.5, "String toNumber returned an unexpected result");
}

void testInvalidArguments()
{
    NativeRegistry registry;

    registerStandardLibraries(registry);

    expectRuntimeError([&]() { callFunction(registry, "math", "sum", {2.0}); },
                       "Math sum accepted an invalid argument count");

    expectRuntimeError([&]()
                       { callFunction(registry, "math", "sum", {std::string("invalid"), 3.0}); },
                       "Math sum accepted an invalid argument type");

    expectRuntimeError([&]() { callFunction(registry, "math", "PI", {1.0}); },
                       "Math PI accepted an unexpected argument");

    expectRuntimeError([&]() { callFunction(registry, "string", "length", {}); },
                       "String length accepted an invalid argument count");

    expectRuntimeError([&]() { callFunction(registry, "string", "length", {42.0}); },
                       "String length accepted an invalid argument type");

    expectRuntimeError([&]()
                       { callFunction(registry, "string", "toNumber", {std::string("invalid")}); },
                       "String toNumber accepted an invalid numeric string");
}

void testDuplicateRegistration()
{
    NativeRegistry registry;

    registerStandardLibraries(registry);

    expectRuntimeError([&]() { registerMathLibrary(registry); },
                       "Duplicate math registration was accepted");

    expectRuntimeError([&]() { registerStringLibrary(registry); },
                       "Duplicate string registration was accepted");

    expectRuntimeError([&]() { registerStandardLibraries(registry); },
                       "Duplicate standard library registration was accepted");

    require(registry.hasLibrary("math"), "Math library was lost after duplicate registration");

    require(registry.hasLibrary("string"), "String library was lost after duplicate registration");

    const RuntimeValue result = callFunction(registry, "math", "sum", {2.0, 3.0});

    const auto* value = std::get_if<double>(&result);

    require(value != nullptr && *value == 5.0, "Math sum was affected by duplicate registration");
}

void testRegistryIsolation()
{
    NativeRegistry first;
    NativeRegistry second;

    registerMathLibrary(first);
    registerStringLibrary(second);

    require(first.hasLibrary("math"), "First registry should contain math");

    require(!first.hasLibrary("string"), "First registry should not contain string");

    require(second.hasLibrary("string"), "Second registry should contain string");

    require(!second.hasLibrary("math"), "Second registry should not contain math");

    registerStringLibrary(first);
    registerMathLibrary(second);

    require(first.hasLibrary("math") && first.hasLibrary("string"),
            "First registry should contain both libraries");

    require(second.hasLibrary("math") && second.hasLibrary("string"),
            "Second registry should contain both libraries");
}
} // namespace

int main()
{
    try
    {
        testStandardLibraryRegistration();
        testMathRegistration();
        testStringRegistration();
        testFunctionLookup();
        testMathSum();
        testMathPI();
        testStringLength();
        testStringReverse();
        testStringToNumber();
        testInvalidArguments();
        testDuplicateRegistration();
        testRegistryIsolation();

        std::cout << "All standard library tests passed.\n";

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Standard library test failed: " << error.what() << '\n';

        return 1;
    }
}
