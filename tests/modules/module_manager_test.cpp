#include "hurtip/modules/module_manager.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace
{
    using namespace hurtip;

    void require(
        bool condition,
        const std::string& message)
    {
        if (!condition)
        {
            throw std::runtime_error(message);
        }
    }

    template <typename Callable>
    void expectRuntimeError(
        Callable callable,
        const std::string& message)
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

    NativeFunctionRegistry createTestLibrary()
    {
        NativeFunctionRegistry functions;

        functions.emplace(
            "answer",
            [](const std::vector<RuntimeValue>&) -> RuntimeValue
            {
                return 42.0;
            });

        return functions;
    }

    void testEmptyManager()
    {
        ModuleManager manager;

        require(
            !manager.hasNativeLibrary("test"),
            "New module manager should be empty");

        require(
            manager.findNativeFunction("test", "answer") == nullptr,
            "Function should not exist in an empty manager");
    }

    void testNativeLibraryRegistration()
    {
        ModuleManager manager;

        manager.registerNativeLibrary(
            "test",
            createTestLibrary());

        require(
            manager.hasNativeLibrary("test"),
            "Native library was not registered");
    }

    void testNativeFunctionLookup()
    {
        ModuleManager manager;

        manager.registerNativeLibrary(
            "test",
            createTestLibrary());

        require(
            manager.findNativeFunction("test", "answer") != nullptr,
            "Native function was not found");
    }

    void testNativeFunctionExecution()
    {
        ModuleManager manager;

        manager.registerNativeLibrary(
            "test",
            createTestLibrary());

        const auto* function =
            manager.findNativeFunction("test", "answer");

        require(
            function != nullptr,
            "Native function was not found");

        const RuntimeValue result = (*function)({});

        const auto* value = std::get_if<double>(&result);

        require(
            value != nullptr && *value == 42.0,
            "Native function returned an unexpected result");
    }

    void testUnknownLibrary()
    {
        ModuleManager manager;

        require(
            !manager.hasNativeLibrary("unknown"),
            "Unknown library should not exist");

        require(
            manager.findNativeFunction("unknown", "answer") == nullptr,
            "Unknown library returned a function");
    }

    void testUnknownFunction()
    {
        ModuleManager manager;

        manager.registerNativeLibrary(
            "test",
            createTestLibrary());

        require(
            manager.findNativeFunction("test", "unknown") == nullptr,
            "Unknown function should not exist");
    }

    void testRegistryInjection()
    {
        NativeRegistry registry;

        registry.registerLibrary(
            "test",
            createTestLibrary());

        ModuleManager manager(std::move(registry));

        require(
            manager.hasNativeLibrary("test"),
            "Injected library was not preserved");

        const auto* function =
            manager.findNativeFunction("test", "answer");

        require(
            function != nullptr,
            "Injected native function was not preserved");

        const RuntimeValue result = (*function)({});

        const auto* value = std::get_if<double>(&result);

        require(
            value != nullptr && *value == 42.0,
            "Injected function returned an unexpected result");
    }

    void testDuplicateRegistration()
    {
        ModuleManager manager;

        manager.registerNativeLibrary(
            "test",
            createTestLibrary());

        expectRuntimeError(
            [&]()
            {
                manager.registerNativeLibrary(
                    "test",
                    createTestLibrary());
            },
            "Duplicate native library registration was accepted");

        require(
            manager.hasNativeLibrary("test"),
            "Original library was lost after duplicate registration");

        const auto* function =
            manager.findNativeFunction("test", "answer");

        require(
            function != nullptr,
            "Original function was lost after duplicate registration");

        const RuntimeValue result = (*function)({});

        const auto* value = std::get_if<double>(&result);

        require(
            value != nullptr && *value == 42.0,
            "Original function was affected by duplicate registration");
    }

    void testInvalidRegistration()
    {
        ModuleManager manager;

        expectRuntimeError(
            [&]()
            {
                manager.registerNativeLibrary(
                    "",
                    createTestLibrary());
            },
            "Empty library name was accepted");

        expectRuntimeError(
            [&]()
            {
                manager.registerNativeLibrary(
                    "empty",
                    NativeFunctionRegistry{});
            },
            "Empty native library was accepted");

        require(
            !manager.hasNativeLibrary(""),
            "Invalid library name was registered");

        require(
            !manager.hasNativeLibrary("empty"),
            "Invalid library was partially registered");
    }

    void testManagerIsolation()
    {
        ModuleManager first;
        ModuleManager second;

        first.registerNativeLibrary(
            "first",
            createTestLibrary());

        second.registerNativeLibrary(
            "second",
            createTestLibrary());

        require(
            first.hasNativeLibrary("first"),
            "First manager lost its library");

        require(
            !first.hasNativeLibrary("second"),
            "Second library leaked into first manager");

        require(
            second.hasNativeLibrary("second"),
            "Second manager lost its library");

        require(
            !second.hasNativeLibrary("first"),
            "First library leaked into second manager");
    }

} // namespace

int main()
{
    try
    {
        testEmptyManager();
        testNativeLibraryRegistration();
        testNativeFunctionLookup();
        testNativeFunctionExecution();
        testUnknownLibrary();
        testUnknownFunction();
        testRegistryInjection();
        testDuplicateRegistration();
        testInvalidRegistration();
        testManagerIsolation();

        std::cout << "All module manager tests passed.\n";

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Module manager test failed: "
                  << error.what() << '\n';

        return 1;
    }
}
