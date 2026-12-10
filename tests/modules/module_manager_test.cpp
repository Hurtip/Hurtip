#include "hurtip/modules/module_manager.hpp"
#include "hurtip/environment/environment.hpp"

#include <exception>
#include <iostream>
#include <memory>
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


    void testNativeAliasRegistration()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());

        require(
            manager.registerNativeAlias("t", "test"),
            "Native alias registration failed");

        require(
            manager.hasNativeAlias("t"),
            "Registered native alias was not found");
    }

    void testNativeAliasLookup()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());
        manager.registerNativeAlias("t", "test");

        const auto* library = manager.findNativeAlias("t");

        require(
            library != nullptr && *library == "test",
            "Native alias resolved to an unexpected library");
    }

    void testUnknownNativeAlias()
    {
        ModuleManager manager;

        require(
            !manager.hasNativeAlias("unknown"),
            "Unknown native alias should not exist");

        require(
            manager.findNativeAlias("unknown") == nullptr,
            "Unknown native alias returned a library");
    }

    void testRepeatedNativeAlias()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());

        require(
            manager.registerNativeAlias("t", "test"),
            "Initial alias registration failed");

        require(
            manager.registerNativeAlias("t", "test"),
            "Repeated alias registration should be accepted");

        const auto* library = manager.findNativeAlias("t");

        require(
            library != nullptr && *library == "test",
            "Repeated registration changed the alias");
    }

    void testNativeAliasConflict()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("first", createTestLibrary());
        manager.registerNativeLibrary("second", createTestLibrary());

        require(
            manager.registerNativeAlias("shared", "first"),
            "Initial alias registration failed");

        require(
            !manager.registerNativeAlias("shared", "second"),
            "Conflicting alias registration was accepted");

        const auto* library = manager.findNativeAlias("shared");

        require(
            library != nullptr && *library == "first",
            "Conflicting registration replaced the original alias");
    }

    void testEmptyNativeAlias()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());

        expectRuntimeError(
            [&]()
            {
                manager.registerNativeAlias("", "test");
            },
            "Empty native alias was accepted");

        require(
            !manager.hasNativeAlias(""),
            "Empty native alias was registered");
    }

    void testAliasForUnknownLibrary()
    {
        ModuleManager manager;

        expectRuntimeError(
            [&]()
            {
                manager.registerNativeAlias("missing", "unknown");
            },
            "Alias for an unknown library was accepted");

        require(
            !manager.hasNativeAlias("missing"),
            "Invalid alias was partially registered");
    }

    void testMultipleNativeAliases()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());

        require(
            manager.registerNativeAlias("first", "test"),
            "First alias registration failed");

        require(
            manager.registerNativeAlias("second", "test"),
            "Second alias registration failed");

        const auto* first = manager.findNativeAlias("first");
        const auto* second = manager.findNativeAlias("second");

        require(
            first != nullptr && second != nullptr &&
            *first == "test" && *second == "test",
            "Multiple aliases did not resolve to the same library");
    }

    void testNativeFunctionThroughAlias()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());
        manager.registerNativeAlias("t", "test");

        const auto* library = manager.findNativeAlias("t");

        require(
            library != nullptr,
            "Native alias was not found");

        const auto* function =
            manager.findNativeFunction(*library, "answer");

        require(
            function != nullptr,
            "Native function was not found through alias");

        const RuntimeValue result = (*function)({});
        const auto* value = std::get_if<double>(&result);

        require(
            value != nullptr && *value == 42.0,
            "Native function returned an unexpected result");
    }

    void testNativeAliasIsolation()
    {
        ModuleManager first;
        ModuleManager second;

        first.registerNativeLibrary("first", createTestLibrary());
        second.registerNativeLibrary("second", createTestLibrary());

        require(
            first.registerNativeAlias("shared", "first"),
            "First manager alias registration failed");

        require(
            !second.hasNativeAlias("shared"),
            "Alias leaked into the second manager");

        require(
            second.registerNativeAlias("shared", "second"),
            "Second manager alias registration failed");

        const auto* firstLibrary = first.findNativeAlias("shared");
        const auto* secondLibrary = second.findNativeAlias("shared");

        require(
            firstLibrary != nullptr && *firstLibrary == "first",
            "First manager alias was affected");

        require(
            secondLibrary != nullptr && *secondLibrary == "second",
            "Second manager alias was affected");
    }

    void testModuleNamespaceRegistration()
    {
        ModuleManager manager;

        require(
            manager.registerModuleNamespace("m", "/modules/test.hurtip"),
            "Module namespace registration failed");

        require(
            manager.hasModuleNamespace("m"),
            "Registered module namespace was not found");
    }

    void testModuleNamespaceLookup()
    {
        ModuleManager manager;

        manager.registerModuleNamespace("m", "/modules/test.hurtip");

        const auto* functions = manager.findModuleNamespace("m");

        require(
            functions != nullptr,
            "Module namespace was not found");

        require(
            functions->empty(),
            "New module namespace should have an empty registry");
    }

    void testUnknownModuleNamespace()
    {
        ModuleManager manager;

        require(
            !manager.hasModuleNamespace("unknown"),
            "Unknown module namespace should not exist");

        require(
            manager.findModuleNamespace("unknown") == nullptr,
            "Unknown namespace returned a function registry");

        require(
            manager.findModuleKey("unknown") == nullptr,
            "Unknown namespace returned a module key");
    }

    void testModuleKeyLookup()
    {
        ModuleManager manager;

        manager.registerModuleNamespace("m", "/modules/test.hurtip");

        const auto* key = manager.findModuleKey("m");

        require(
            key != nullptr && *key == "/modules/test.hurtip",
            "Namespace resolved to an unexpected module key");
    }

    void testRepeatedModuleNamespace()
    {
        ModuleManager manager;

        require(
            manager.registerModuleNamespace("m", "/modules/test.hurtip"),
            "Initial namespace registration failed");

        require(
            manager.registerModuleNamespace("m", "/modules/test.hurtip"),
            "Repeated namespace registration should be accepted");

        const auto* key = manager.findModuleKey("m");

        require(
            key != nullptr && *key == "/modules/test.hurtip",
            "Repeated registration changed the module key");
    }

    void testModuleNamespaceConflict()
    {
        ModuleManager manager;

        require(
            manager.registerModuleNamespace("m", "/modules/first.hurtip"),
            "Initial namespace registration failed");

        require(
            !manager.registerModuleNamespace("m", "/modules/second.hurtip"),
            "Conflicting namespace registration was accepted");

        const auto* key = manager.findModuleKey("m");

        require(
            key != nullptr && *key == "/modules/first.hurtip",
            "Conflicting registration replaced the original namespace");
    }

    void testEmptyModuleNamespaceAlias()
    {
        ModuleManager manager;

        expectRuntimeError(
            [&]()
            {
                manager.registerModuleNamespace("", "/modules/test.hurtip");
            },
            "Empty module namespace alias was accepted");

        require(
            !manager.hasModuleNamespace(""),
            "Invalid namespace alias was registered");
    }

    void testEmptyModuleKey()
    {
        ModuleManager manager;

        expectRuntimeError(
            [&]()
            {
                manager.registerModuleNamespace("m", "");
            },
            "Empty module key was accepted");

        require(
            !manager.hasModuleNamespace("m"),
            "Invalid module namespace was partially registered");
    }

    void testSharedModuleFunctionRegistry()
    {
        ModuleManager manager;

        FunctionRegistry functions;
        functions.emplace("original", nullptr);

        require(
            manager.registerModuleNamespace(
                "first", "/modules/test.hurtip", std::move(functions)),
            "First alias registration failed");

        require(
            manager.registerModuleNamespace(
                "second", "/modules/test.hurtip"),
            "Second alias registration failed");

        auto* first = manager.findModuleNamespace("first");
        auto* second = manager.findModuleNamespace("second");

        require(
            first != nullptr && first == second,
            "Aliases do not share the same function registry");

        first->emplace("additional", nullptr);

        require(
            second->count("original") == 1 &&
            second->count("additional") == 1,
            "Registry changes were not shared between aliases");

        const ModuleManager& constantManager = manager;

        require(
            constantManager.findModuleNamespace("second") == first,
            "Const lookup returned a different registry");
    }

    void testSharedRegistryAliasRemoval()
    {
        ModuleManager manager;

        manager.registerModuleNamespace(
            "first", "/modules/test.hurtip");

        manager.registerModuleNamespace(
            "second", "/modules/test.hurtip");

        auto* registry = manager.findModuleNamespace("first");

        require(
            registry != nullptr,
            "Shared registry was not initialized");

        registry->emplace("preserved", nullptr);

        require(
            manager.removeModuleNamespace("first"),
            "First alias removal failed");

        require(
            manager.findModuleNamespace("first") == nullptr,
            "Removed alias remains accessible");

        const auto* remaining =
            manager.findModuleNamespace("second");

        require(
            remaining != nullptr &&
            remaining->count("preserved") == 1,
            "Remaining alias lost its function registry");
    }

    void testLastAliasRegistryCleanup()
    {
        ModuleManager manager;

        manager.registerModuleNamespace(
            "first", "/modules/test.hurtip");

        manager.registerModuleNamespace(
            "second", "/modules/test.hurtip");

        auto* registry = manager.findModuleNamespace("first");

        require(
            registry != nullptr,
            "Initial registry was not found");

        registry->emplace("obsolete", nullptr);

        require(
            manager.removeModuleNamespace("first"),
            "First alias removal failed");

        require(
            manager.removeModuleNamespace("second"),
            "Last alias removal failed");

        require(
            manager.registerModuleNamespace(
                "reloaded", "/modules/test.hurtip"),
            "Module registration after cleanup failed");

        const auto* reloaded =
            manager.findModuleNamespace("reloaded");

        require(
            reloaded != nullptr && reloaded->empty(),
            "Removed registry retained obsolete functions");
    }

    void testMultipleModuleAliases()
    {
        ModuleManager manager;

        require(
            manager.registerModuleNamespace("first", "/modules/test.hurtip"),
            "First module alias registration failed");

        require(
            manager.registerModuleNamespace("second", "/modules/test.hurtip"),
            "Second module alias registration failed");

        const auto* first = manager.findModuleKey("first");
        const auto* second = manager.findModuleKey("second");

        require(
            first != nullptr && second != nullptr &&
            *first == *second &&
            *first == "/modules/test.hurtip",
            "Module aliases did not resolve to the same module");
    }

    void testModuleNamespaceRemoval()
    {
        ModuleManager manager;

        manager.registerModuleNamespace("m", "/modules/test.hurtip");

        require(
            manager.removeModuleNamespace("m"),
            "Module namespace removal failed");

        require(
            !manager.hasModuleNamespace("m"),
            "Removed namespace still exists");

        require(
            manager.findModuleNamespace("m") == nullptr,
            "Removed namespace retained its function registry");

        require(
            manager.findModuleKey("m") == nullptr,
            "Removed namespace retained its module key");
    }

    void testUnknownModuleNamespaceRemoval()
    {
        ModuleManager manager;

        require(
            !manager.removeModuleNamespace("unknown"),
            "Removing an unknown namespace should return false");
    }

    void testModuleNamespaceReuse()
    {
        ModuleManager manager;

        manager.registerModuleNamespace("m", "/modules/first.hurtip");

        require(
            manager.removeModuleNamespace("m"),
            "Original namespace removal failed");

        require(
            manager.registerModuleNamespace("m", "/modules/second.hurtip"),
            "Removed namespace alias could not be reused");

        const auto* key = manager.findModuleKey("m");

        require(
            key != nullptr && *key == "/modules/second.hurtip",
            "Reused alias resolved to an unexpected module");
    }

    void testModuleConflictWithNativeAlias()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());
        manager.registerNativeAlias("shared", "test");

        require(
            !manager.registerModuleNamespace(
                "shared", "/modules/test.hurtip"),
            "Module namespace reused an existing native alias");

        require(
            !manager.hasModuleNamespace("shared"),
            "Conflicting module namespace was registered");

        const auto* library = manager.findNativeAlias("shared");

        require(
            library != nullptr && *library == "test",
            "Original native alias was affected");
    }

    void testNativeAliasConflictWithModule()
    {
        ModuleManager manager;

        manager.registerNativeLibrary("test", createTestLibrary());
        manager.registerModuleNamespace("shared", "/modules/test.hurtip");

        require(
            !manager.registerNativeAlias("shared", "test"),
            "Native alias reused an existing module namespace");

        require(
            !manager.hasNativeAlias("shared"),
            "Conflicting native alias was registered");

        const auto* key = manager.findModuleKey("shared");

        require(
            key != nullptr && *key == "/modules/test.hurtip",
            "Original module namespace was affected");
    }

    void testModuleNamespaceIsolation()
    {
        ModuleManager first;
        ModuleManager second;

        first.registerModuleNamespace("shared", "/modules/first.hurtip");

        require(
            !second.hasModuleNamespace("shared"),
            "Module namespace leaked into another manager");

        require(
            second.registerModuleNamespace(
                "shared", "/modules/second.hurtip"),
            "Second manager namespace registration failed");

        const auto* firstKey = first.findModuleKey("shared");
        const auto* secondKey = second.findModuleKey("shared");

        require(
            firstKey != nullptr &&
            *firstKey == "/modules/first.hurtip",
            "First manager namespace was affected");

        require(
            secondKey != nullptr &&
            *secondKey == "/modules/second.hurtip",
            "Second manager namespace was affected");
    }

    void testModuleFunctionRegistryPreservation()
    {
        ModuleManager manager;

        FunctionRegistry functions;
        functions.emplace("original", nullptr);

        require(
            manager.registerModuleNamespace(
                "m", "/modules/test.hurtip", std::move(functions)),
            "Initial function registry registration failed");

        auto* registry = manager.findModuleNamespace("m");

        require(
            registry != nullptr,
            "Module function registry was not found");

        require(
            registry->count("original") == 1,
            "Initial function was not preserved");

        registry->emplace("additional", nullptr);

        FunctionRegistry replacement;
        replacement.emplace("replacement", nullptr);

        require(
            manager.registerModuleNamespace(
                "m", "/modules/test.hurtip", std::move(replacement)),
            "Repeated namespace registration failed");

        const auto* preserved = manager.findModuleNamespace("m");

        require(
            preserved != nullptr &&
            preserved->size() == 2 &&
            preserved->count("original") == 1 &&
            preserved->count("additional") == 1 &&
            preserved->count("replacement") == 0,
            "Repeated registration replaced the original functions");
    }

    void testConstModuleNamespaceLookup()
    {
        ModuleManager manager;

        manager.registerModuleNamespace("m", "/modules/test.hurtip");

        const ModuleManager& constantManager = manager;

        require(
            constantManager.hasModuleNamespace("m"),
            "Const manager could not find the namespace");

        require(
            constantManager.findModuleNamespace("m") != nullptr,
            "Const manager could not access the function registry");

        const auto* key = constantManager.findModuleKey("m");

        require(
            key != nullptr && *key == "/modules/test.hurtip",
            "Const manager returned an unexpected module key");

        require(
            constantManager.findModuleNamespace("unknown") == nullptr,
            "Const manager returned an unknown namespace");
    }

    void testDistinctModulesWithEmptyRegistries()
    {
        ModuleManager manager;

        require(
            manager.registerModuleNamespace(
                "shared", "/modules/first.hurtip", {}),
            "First empty module registration failed");

        require(
            !manager.registerModuleNamespace(
                "shared", "/modules/second.hurtip", {}),
            "Distinct modules with empty registries were treated as equal");

        const auto* key = manager.findModuleKey("shared");

        require(
            key != nullptr && *key == "/modules/first.hurtip",
            "Conflicting empty module replaced the original module");
    }

    void testModuleEnvironmentRegistration()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.findModuleEnvironment(key) == nullptr,
            "New module should not have an environment");

        auto environment = std::make_shared<Environment>();

        require(
            manager.setModuleEnvironment(key, environment),
            "Module environment registration failed");

        const ModuleManager& constantManager = manager;

        require(
            constantManager.findModuleEnvironment(key) == environment,
            "Module environment identity was not preserved");
    }

    void testUnknownModuleEnvironment()
    {
        ModuleManager manager;
        auto environment = std::make_shared<Environment>();

        require(
            !manager.setModuleEnvironment(
                "/modules/unknown.hurtip", environment),
            "Unknown module accepted an environment");

        require(
            manager.findModuleEnvironment(
                "/modules/unknown.hurtip") == nullptr,
            "Unknown module returned an environment");
    }

    void testNullModuleEnvironment()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            !manager.setModuleEnvironment(key, nullptr),
            "Module accepted a null environment");

        require(
            manager.findModuleEnvironment(key) == nullptr,
            "Null environment registration changed module state");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Valid environment was rejected after null registration");
    }

    void testModuleEnvironmentPreservation()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        auto original = std::make_shared<Environment>();
        auto replacement = std::make_shared<Environment>();

        require(
            original->define("value", 42.0),
            "Initial variable definition failed");

        require(
            manager.setModuleEnvironment(key, original),
            "Initial environment registration failed");

        require(
            !manager.setModuleEnvironment(key, replacement),
            "Existing module environment was replaced");

        require(
            !manager.setModuleEnvironment(key, nullptr),
            "Existing module environment accepted null");

        require(
            manager.findModuleEnvironment(key) == original,
            "Original environment was not preserved");

        RuntimeValue value = 0.0;

        require(
            original->get("value", value) &&
            value == RuntimeValue{42.0},
            "Persistent variable was not preserved");
    }

    void testSharedModuleEnvironment()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("first", key),
            "First alias registration failed");

        auto environment = std::make_shared<Environment>();

        require(
            manager.setModuleEnvironment(key, environment),
            "Environment registration failed");

        require(
            manager.registerModuleNamespace("second", key),
            "Second alias registration failed");

        const auto* firstKey = manager.findModuleKey("first");
        const auto* secondKey = manager.findModuleKey("second");

        require(
            firstKey != nullptr && secondKey != nullptr,
            "Module key lookup failed");

        auto first = manager.findModuleEnvironment(*firstKey);
        auto second = manager.findModuleEnvironment(*secondKey);

        require(
            first != nullptr && first == second &&
            first == environment,
            "Aliases do not share the original environment");

        require(
            first->define("shared", 42.0),
            "Shared variable definition failed");

        RuntimeValue value = 0.0;

        require(
            second->get("shared", value) &&
            value == RuntimeValue{42.0},
            "Shared variable was not visible through second alias");

        require(
            second->assign("shared", 100.0),
            "Shared variable assignment failed");

        require(
            first->get("shared", value) &&
            value == RuntimeValue{100.0},
            "Shared variable update was not preserved");
    }

    void testModuleEnvironmentIsolation()
    {
        ModuleManager manager;

        const std::string firstKey = "/modules/first.hurtip";
        const std::string secondKey = "/modules/second.hurtip";

        require(
            manager.registerModuleNamespace("first", firstKey),
            "First module registration failed");

        require(
            manager.registerModuleNamespace("second", secondKey),
            "Second module registration failed");

        auto first = std::make_shared<Environment>();
        auto second = std::make_shared<Environment>();

        require(
            manager.setModuleEnvironment(firstKey, first),
            "First environment registration failed");

        require(
            manager.setModuleEnvironment(secondKey, second),
            "Second environment registration failed");

        auto firstEnvironment =
            manager.findModuleEnvironment(firstKey);

        auto secondEnvironment =
            manager.findModuleEnvironment(secondKey);

        require(
            firstEnvironment == first &&
            secondEnvironment == second &&
            firstEnvironment != secondEnvironment,
            "Distinct modules share the same environment");

        require(
            firstEnvironment->define("value", 42.0),
            "First variable definition failed");

        require(
            !secondEnvironment->contains("value"),
            "Variable leaked into another module");

        require(
            secondEnvironment->define("value", 100.0),
            "Second variable definition failed");

        RuntimeValue value = 0.0;

        require(
            firstEnvironment->get("value", value) &&
            value == RuntimeValue{42.0},
            "First module variable was affected");

        require(
            secondEnvironment->get("value", value) &&
            value == RuntimeValue{100.0},
            "Second module variable was affected");
    }

    void testSharedEnvironmentAliasRemoval()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("first", key),
            "First alias registration failed");

        require(
            manager.registerModuleNamespace("second", key),
            "Second alias registration failed");

        auto environment = std::make_shared<Environment>();

        require(
            manager.setModuleEnvironment(key, environment),
            "Environment registration failed");

        require(
            manager.removeModuleNamespace("first"),
            "First alias removal failed");

        require(
            !manager.hasModuleNamespace("first") &&
            manager.hasModuleNamespace("second"),
            "Alias removal affected another alias");

        const auto* remainingKey = manager.findModuleKey("second");

        require(
            remainingKey != nullptr &&
            manager.findModuleEnvironment(*remainingKey) == environment,
            "Environment was removed while another alias existed");
    }

    void testLastAliasEnvironmentCleanup()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        auto environment = std::make_shared<Environment>();
        std::weak_ptr<Environment> observer = environment;

        require(
            manager.setModuleEnvironment(key, environment),
            "Environment registration failed");

        environment.reset();

        require(
            !observer.expired(),
            "Manager did not retain environment ownership");

        require(
            manager.removeModuleNamespace("m"),
            "Last alias removal failed");

        require(
            manager.findModuleEnvironment(key) == nullptr,
            "Removed module retained its environment");

        require(
            observer.expired(),
            "Environment was not released after last alias removal");

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration after cleanup failed");

        require(
            manager.findModuleEnvironment(key) == nullptr,
            "Recreated module retained an old environment");
    }


    struct TrackedASTNode : ASTNode
    {
        explicit TrackedASTNode(int& counter)
            : destructionCount(counter)
        {
        }

        ~TrackedASTNode() override
        {
            ++destructionCount;
        }

        int& destructionCount;
    };

    void testModuleStatementsRegistration()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.findModuleStatements(key) == nullptr,
            "New module should not have an AST");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        statements->push_back(std::make_unique<ASTNode>());

        const auto* original = statements.get();
        const auto* node = statements->front().get();

        require(
            manager.setModuleStatements(key, std::move(statements)),
            "Module AST registration failed");

        require(
            statements == nullptr,
            "AST ownership was not transferred");

        const ModuleManager& constantManager = manager;
        const auto* stored = constantManager.findModuleStatements(key);

        require(
            stored != nullptr && stored == original,
            "Module AST identity was not preserved");

        require(
            stored->size() == 1 && stored->front().get() == node,
            "AST node identity was not preserved");
    }

    void testUnknownModuleStatements()
    {
        int destructionCount = 0;
        ModuleManager manager;

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        statements->push_back(
            std::make_unique<TrackedASTNode>(destructionCount));

        require(
            !manager.setModuleStatements(
                "/modules/unknown.hurtip", std::move(statements)),
            "Unknown module accepted an AST");

        require(
            destructionCount == 1,
            "Rejected AST was not destroyed");

        require(
            manager.findModuleStatements(
                "/modules/unknown.hurtip") == nullptr,
            "Unknown module returned an AST");
    }

    void testNullModuleStatements()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            !manager.setModuleStatements(key, nullptr),
            "Module accepted a null AST");

        require(
            manager.findModuleStatements(key) == nullptr,
            "Null AST changed module state");
    }

    void testEmptyModuleStatements()
    {
        ModuleManager manager;
        const std::string key = "/modules/empty.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "Empty AST was rejected");

        const auto* statements = manager.findModuleStatements(key);

        require(
            statements != nullptr && statements->empty(),
            "Empty AST was not preserved");
    }

    void testModuleStatementsPreservation()
    {
        int originalDestroyed = 0;
        int replacementDestroyed = 0;
        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        auto original =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        original->push_back(
            std::make_unique<TrackedASTNode>(originalDestroyed));

        const auto* identity = original.get();

        require(
            manager.setModuleStatements(key, std::move(original)),
            "Initial AST registration failed");

        auto replacement =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        replacement->push_back(
            std::make_unique<TrackedASTNode>(replacementDestroyed));

        require(
            !manager.setModuleStatements(key, std::move(replacement)),
            "Existing AST was replaced");

        require(
            replacementDestroyed == 1,
            "Rejected replacement was not destroyed");

        require(
            !manager.setModuleStatements(key, nullptr),
            "Existing module accepted a null AST");

        require(
            manager.findModuleStatements(key) == identity &&
            originalDestroyed == 0,
            "Original AST was not preserved");

        require(
            manager.removeModuleNamespace("m"),
            "Module removal failed");

        require(
            originalDestroyed == 1,
            "Original AST was not destroyed");
    }


    void testSharedModuleStatements()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("first", key),
            "First alias registration failed");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        statements->push_back(std::make_unique<ASTNode>());

        const auto* identity = statements.get();

        require(
            manager.setModuleStatements(key, std::move(statements)),
            "AST registration failed");

        require(
            manager.registerModuleNamespace("second", key),
            "Second alias registration failed");

        const auto* firstKey = manager.findModuleKey("first");
        const auto* secondKey = manager.findModuleKey("second");

        require(
            firstKey != nullptr && secondKey != nullptr,
            "Module keys were not found");

        require(
            manager.findModuleStatements(*firstKey) == identity &&
            manager.findModuleStatements(*secondKey) == identity,
            "Aliases do not share the same AST");
    }

    void testModuleStatementsIsolation()
    {
        ModuleManager manager;

        const std::string firstKey = "/modules/first.hurtip";
        const std::string secondKey = "/modules/second.hurtip";

        require(
            manager.registerModuleNamespace("first", firstKey),
            "First module registration failed");

        require(
            manager.registerModuleNamespace("second", secondKey),
            "Second module registration failed");

        auto first =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        auto second =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        first->push_back(std::make_unique<ASTNode>());
        second->push_back(std::make_unique<ASTNode>());

        first->front()->line = 10;
        second->front()->line = 20;

        require(
            manager.setModuleStatements(firstKey, std::move(first)),
            "First AST registration failed");

        require(
            manager.setModuleStatements(secondKey, std::move(second)),
            "Second AST registration failed");

        const auto* firstAST = manager.findModuleStatements(firstKey);
        const auto* secondAST = manager.findModuleStatements(secondKey);

        require(
            firstAST != nullptr && secondAST != nullptr,
            "Module AST was not found");

        require(
            firstAST != secondAST &&
            firstAST->front().get() != secondAST->front().get(),
            "Distinct modules share AST ownership");

        require(
            firstAST->front()->line == 10 &&
            secondAST->front()->line == 20,
            "Module AST contents were not isolated");
    }

    void testSharedStatementsAliasRemoval()
    {
        int destructionCount = 0;
        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("first", key),
            "First alias registration failed");

        require(
            manager.registerModuleNamespace("second", key),
            "Second alias registration failed");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        statements->push_back(
            std::make_unique<TrackedASTNode>(destructionCount));

        const auto* identity = statements.get();

        require(
            manager.setModuleStatements(key, std::move(statements)),
            "AST registration failed");

        require(
            manager.removeModuleNamespace("first"),
            "First alias removal failed");

        require(
            destructionCount == 0,
            "AST was destroyed while another alias exists");

        const auto* remainingKey = manager.findModuleKey("second");

        require(
            remainingKey != nullptr &&
            manager.findModuleStatements(*remainingKey) == identity,
            "Remaining alias lost its AST");

        require(
            manager.removeModuleNamespace("second"),
            "Last alias removal failed");

        require(
            destructionCount == 1,
            "AST was not destroyed after last alias removal");

        require(
            manager.findModuleStatements(key) == nullptr,
            "Removed module retained its AST");
    }

    void testLastAliasStatementsCleanup()
    {
        int destructionCount = 0;
        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        statements->push_back(
            std::make_unique<TrackedASTNode>(destructionCount));

        require(
            manager.setModuleStatements(key, std::move(statements)),
            "AST registration failed");

        require(
            manager.removeModuleNamespace("m"),
            "Module removal failed");

        require(
            destructionCount == 1 &&
            manager.findModuleStatements(key) == nullptr,
            "Module AST cleanup failed");

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration after cleanup failed");

        require(
            manager.findModuleStatements(key) == nullptr,
            "Recreated module retained an old AST");

        auto replacement =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        replacement->push_back(
            std::make_unique<TrackedASTNode>(destructionCount));

        require(
            manager.setModuleStatements(key, std::move(replacement)),
            "New AST registration failed");

        require(
            destructionCount == 1,
            "New AST was destroyed prematurely");

        require(
            manager.removeModuleNamespace("m"),
            "Recreated module removal failed");

        require(
            destructionCount == 2,
            "New AST cleanup failed");
    }


    void testUnknownModuleState()
    {
        ModuleManager manager;
        const std::string key = "/modules/unknown.hurtip";

        require(
            !manager.findModuleState(key).has_value(),
            "Unknown module returned a state");

        require(
            !manager.markModuleLoaded(key),
            "Unknown module was marked as loaded");

        require(
            !manager.findModuleState(key).has_value(),
            "Failed transition created a module record");
    }

    void testInitialModuleState()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        const ModuleManager& constantManager = manager;

        require(
            constantManager.findModuleState(key) ==
                ModuleState::Loading,
            "New module should be in Loading state");
    }

    void testModuleStateWithoutResources()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            !manager.markModuleLoaded(key),
            "Module without resources was marked as loaded");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Rejected transition changed module state");
    }

    void testModuleStateWithoutEnvironment()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "AST registration failed");

        require(
            !manager.markModuleLoaded(key),
            "Module without environment was marked as loaded");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Rejected transition changed module state");
    }

    void testModuleStateWithoutStatements()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Environment registration failed");

        require(
            !manager.markModuleLoaded(key),
            "Module without AST was marked as loaded");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Rejected transition changed module state");
    }

    void testModuleStateTransition()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Environment registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "AST registration failed");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Module state changed before loading completed");

        require(
            manager.markModuleLoaded(key),
            "Valid module state transition failed");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loaded,
            "Module did not transition to Loaded");

        require(
            !manager.markModuleLoaded(key),
            "Repeated state transition was accepted");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loaded,
            "Repeated transition changed module state");
    }


    void testSharedModuleState()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("first", key),
            "First alias registration failed");

        require(
            manager.registerModuleNamespace("second", key),
            "Second alias registration failed");

        const auto* firstKey = manager.findModuleKey("first");
        const auto* secondKey = manager.findModuleKey("second");

        require(
            firstKey != nullptr && secondKey != nullptr,
            "Module keys were not found");

        require(
            manager.findModuleState(*firstKey) ==
                ModuleState::Loading &&
            manager.findModuleState(*secondKey) ==
                ModuleState::Loading,
            "Aliases do not share the Loading state");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Environment registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "AST registration failed");

        require(
            manager.markModuleLoaded(*firstKey),
            "Module state transition failed");

        require(
            manager.findModuleState(*secondKey) ==
                ModuleState::Loaded,
            "Second alias did not observe the Loaded state");

        require(
            manager.registerModuleNamespace("third", key),
            "Late alias registration failed");

        const auto* thirdKey = manager.findModuleKey("third");

        require(
            thirdKey != nullptr &&
            manager.findModuleState(*thirdKey) ==
                ModuleState::Loaded,
            "Late alias did not preserve the Loaded state");
    }

    void testModuleStateIsolation()
    {
        ModuleManager manager;

        const std::string firstKey = "/modules/first.hurtip";
        const std::string secondKey = "/modules/second.hurtip";

        require(
            manager.registerModuleNamespace("first", firstKey),
            "First module registration failed");

        require(
            manager.registerModuleNamespace("second", secondKey),
            "Second module registration failed");

        require(
            manager.setModuleEnvironment(
                firstKey, std::make_shared<Environment>()),
            "First environment registration failed");

        require(
            manager.setModuleStatements(
                firstKey,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "First AST registration failed");

        require(
            manager.markModuleLoaded(firstKey),
            "First module state transition failed");

        require(
            manager.findModuleState(firstKey) ==
                ModuleState::Loaded &&
            manager.findModuleState(secondKey) ==
                ModuleState::Loading,
            "Module states were not isolated");

        require(
            !manager.markModuleLoaded(secondKey),
            "Incomplete second module was marked as loaded");

        require(
            manager.findModuleState(firstKey) ==
                ModuleState::Loaded &&
            manager.findModuleState(secondKey) ==
                ModuleState::Loading,
            "Rejected transition affected another module");
    }

    void testSharedStateAliasRemoval()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("first", key),
            "First alias registration failed");

        require(
            manager.registerModuleNamespace("second", key),
            "Second alias registration failed");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Environment registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "AST registration failed");

        require(
            manager.markModuleLoaded(key),
            "Module state transition failed");

        require(
            manager.removeModuleNamespace("first"),
            "First alias removal failed");

        require(
            !manager.hasModuleNamespace("first"),
            "Removed alias remains accessible");

        const auto* remainingKey = manager.findModuleKey("second");

        require(
            remainingKey != nullptr &&
            manager.findModuleState(*remainingKey) ==
                ModuleState::Loaded,
            "Remaining alias lost its Loaded state");
    }

    void testLastAliasStateCleanup()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration failed");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Environment registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "AST registration failed");

        require(
            manager.markModuleLoaded(key),
            "Module state transition failed");

        require(
            manager.removeModuleNamespace("m"),
            "Last alias removal failed");

        require(
            !manager.findModuleState(key).has_value(),
            "Removed module retained its state");

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration after cleanup failed");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Recreated module retained an obsolete state");

        require(
            !manager.markModuleLoaded(key),
            "Recreated module retained obsolete resources");
    }

    void testUnknownModuleRollback()
    {
        ModuleManager manager(NativeRegistry{});

        const std::string key = "/modules/unknown.hurtip";

        require(!manager.rollbackModuleLoad(key),
                "Unknown module rollback must fail");

        require(!manager.findModuleState(key).has_value(),
                "Rollback must not create a module");
    }

    void testLoadingModuleRollback()
    {
        ModuleManager manager(NativeRegistry{});

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("m", key),
                "Module registration must succeed");

        require(manager.findModuleState(key) == ModuleState::Loading,
                "Module must initially be loading");

        require(manager.rollbackModuleLoad(key),
                "Loading module rollback must succeed");

        require(!manager.hasModuleNamespace("m"),
                "Rollback must remove the namespace");

        require(!manager.findModuleState(key).has_value(),
                "Rollback must remove the module record");
    }

    void testLoadedModuleRollbackProtection()
    {
        ModuleManager manager(NativeRegistry{});

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("m", key),
                "Module registration must succeed");

        auto environment = std::make_shared<Environment>();

        require(manager.setModuleEnvironment(key, environment),
                "Environment registration must succeed");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        const auto* originalStatements = statements.get();

        require(manager.setModuleStatements(key, std::move(statements)),
                "AST registration must succeed");

        require(manager.markModuleLoaded(key),
                "Module finalization must succeed");

        require(!manager.rollbackModuleLoad(key),
                "Loaded module rollback must fail");

        require(manager.hasModuleNamespace("m"),
                "Loaded module namespace must be preserved");

        require(manager.findModuleState(key) == ModuleState::Loaded,
                "Loaded module state must be preserved");

        require(manager.findModuleEnvironment(key) == environment,
                "Loaded module environment must be preserved");

        require(manager.findModuleStatements(key) == originalStatements,
                "Loaded module AST must be preserved");
    }

    void testRepeatedModuleRollback()
    {
        ModuleManager manager(NativeRegistry{});

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("m", key),
                "Module registration must succeed");

        require(manager.rollbackModuleLoad(key),
                "First rollback must succeed");

        require(!manager.rollbackModuleLoad(key),
                "Repeated rollback must fail");

        require(!manager.findModuleState(key).has_value(),
                "Module must remain absent");

        require(!manager.hasModuleNamespace("m"),
                "Namespace must remain absent");
    }

    void testRollbackMultipleAliases()
    {
        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("first", key),
                "First alias registration must succeed");

        require(manager.registerModuleNamespace("second", key),
                "Second alias registration must succeed");

        require(manager.registerModuleNamespace("third", key),
                "Third alias registration must succeed");

        require(manager.rollbackModuleLoad(key),
                "Module rollback must succeed");

        require(!manager.hasModuleNamespace("first"),
                "First alias must be removed");

        require(!manager.hasModuleNamespace("second"),
                "Second alias must be removed");

        require(!manager.hasModuleNamespace("third"),
                "Third alias must be removed");

        require(!manager.findModuleState(key).has_value(),
                "Module record must be removed");
    }

    void testRollbackModuleIsolation()
    {
        ModuleManager manager;

        const std::string failed = "/modules/failed.hurtip";
        const std::string stable = "/modules/stable.hurtip";
        const std::string pending = "/modules/pending.hurtip";

        require(manager.registerModuleNamespace("failed", failed),
                "Failed module registration must succeed");

        require(manager.registerModuleNamespace("stable", stable),
                "Stable module registration must succeed");

        require(manager.registerModuleNamespace("pending", pending),
                "Pending module registration must succeed");

        auto environment = std::make_shared<Environment>();

        require(manager.setModuleEnvironment(stable, environment),
                "Stable environment registration must succeed");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        const auto* originalStatements = statements.get();

        require(manager.setModuleStatements(stable, std::move(statements)),
                "Stable AST registration must succeed");

        require(manager.markModuleLoaded(stable),
                "Stable module finalization must succeed");

        require(manager.rollbackModuleLoad(failed),
                "Failed module rollback must succeed");

        require(!manager.hasModuleNamespace("failed"),
                "Failed namespace must be removed");

        require(!manager.findModuleState(failed).has_value(),
                "Failed module record must be removed");

        require(manager.hasModuleNamespace("stable"),
                "Stable namespace must be preserved");

        require(manager.findModuleState(stable) == ModuleState::Loaded,
                "Stable module state must be preserved");

        require(manager.findModuleEnvironment(stable) == environment,
                "Stable environment must be preserved");

        require(manager.findModuleStatements(stable) == originalStatements,
                "Stable AST must be preserved");

        require(manager.hasModuleNamespace("pending"),
                "Pending namespace must be preserved");

        require(manager.findModuleState(pending) == ModuleState::Loading,
                "Unrelated loading module must be preserved");
    }

    void testRollbackEnvironmentCleanup()
    {
        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("m", key),
                "Module registration must succeed");

        auto environment = std::make_shared<Environment>();

        std::weak_ptr<Environment> observer = environment;

        require(manager.setModuleEnvironment(key, environment),
                "Environment registration must succeed");

        environment.reset();

        require(!observer.expired(),
                "Module must retain its environment");

        require(manager.rollbackModuleLoad(key),
                "Module rollback must succeed");

        require(observer.expired(),
                "Rollback must release the owned environment");

        require(manager.findModuleEnvironment(key) == nullptr,
                "Removed environment must not be accessible");
    }

    void testRollbackStatementsCleanup()
    {
        int destroyed = 0;

        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("m", key),
                "Module registration must succeed");

        auto statements =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>();

        statements->push_back(
            std::make_unique<TrackedASTNode>(destroyed));

        require(manager.setModuleStatements(key, std::move(statements)),
                "AST registration must succeed");

        require(destroyed == 0,
                "AST must remain alive before rollback");

        require(manager.rollbackModuleLoad(key),
                "Module rollback must succeed");

        require(destroyed == 1,
                "Rollback must destroy the owned AST exactly once");

        require(manager.findModuleStatements(key) == nullptr,
                "Removed AST must not be accessible");

        require(!manager.rollbackModuleLoad(key),
                "Repeated rollback must fail");

        require(destroyed == 1,
                "Repeated rollback must not destroy resources again");
    }

    void testModuleReloadAfterRollback()
    {
        ModuleManager manager;

        const std::string key = "/modules/test.hurtip";

        require(manager.registerModuleNamespace("m", key),
                "Initial module registration must succeed");

        require(manager.setModuleEnvironment(
                    key, std::make_shared<Environment>()),
                "Initial environment registration must succeed");

        require(manager.setModuleStatements(
                    key,
                    std::make_unique<std::vector<std::unique_ptr<ASTNode>>>()),
                "Initial AST registration must succeed");

        require(manager.rollbackModuleLoad(key),
                "Module rollback must succeed");

        require(manager.registerModuleNamespace("m", key),
                "Module registration after rollback must succeed");

        require(manager.findModuleState(key) == ModuleState::Loading,
                "Reloaded module must start in Loading");

        require(manager.findModuleEnvironment(key) == nullptr,
                "Reloaded module must not retain its old environment");

        require(manager.findModuleStatements(key) == nullptr,
                "Reloaded module must not retain its old AST");

        const auto* functions = manager.findModuleNamespace("m");

        require(functions != nullptr && functions->empty(),
                "Reloaded module registry must be empty");

        require(!manager.markModuleLoaded(key),
                "Incomplete reloaded module must not be finalized");

        require(manager.setModuleEnvironment(
                    key, std::make_shared<Environment>()),
                "New environment registration must succeed");

        require(manager.setModuleStatements(
                    key,
                    std::make_unique<std::vector<std::unique_ptr<ASTNode>>>()),
                "New AST registration must succeed");

        require(manager.markModuleLoaded(key),
                "Reloaded module finalization must succeed");

        require(manager.findModuleState(key) == ModuleState::Loaded,
                "Reloaded module must be Loaded");
    }

    void testLoadingModuleStateRecovery()
    {
        ModuleManager manager;
        const std::string key = "/modules/test.hurtip";

        require(
            manager.registerModuleNamespace("m", key),
            "Initial module registration failed");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Initial environment registration failed");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Incomplete module should remain Loading");

        require(
            manager.removeModuleNamespace("m"),
            "Incomplete module removal failed");

        require(
            !manager.findModuleState(key).has_value(),
            "Incomplete module retained its state");

        require(
            manager.registerModuleNamespace("m", key),
            "Module registration after failure failed");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loading,
            "Recovered module did not start in Loading");

        require(
            manager.findModuleEnvironment(key) == nullptr &&
            manager.findModuleStatements(key) == nullptr,
            "Recovered module retained obsolete resources");

        require(
            manager.setModuleEnvironment(
                key, std::make_shared<Environment>()),
            "Recovered environment registration failed");

        require(
            manager.setModuleStatements(
                key,
                std::make_unique<
                    std::vector<std::unique_ptr<ASTNode>>>()),
            "Recovered AST registration failed");

        require(
            manager.markModuleLoaded(key),
            "Recovered module state transition failed");

        require(
            manager.findModuleState(key) ==
                ModuleState::Loaded,
            "Recovered module did not reach Loaded");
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
        testNativeAliasRegistration();
        testNativeAliasLookup();
        testUnknownNativeAlias();
        testRepeatedNativeAlias();
        testNativeAliasConflict();
        testEmptyNativeAlias();
        testAliasForUnknownLibrary();
        testMultipleNativeAliases();
        testNativeFunctionThroughAlias();
        testNativeAliasIsolation();
        testModuleNamespaceRegistration();
        testModuleNamespaceLookup();
        testUnknownModuleNamespace();
        testModuleKeyLookup();
        testRepeatedModuleNamespace();
        testModuleNamespaceConflict();
        testEmptyModuleNamespaceAlias();
        testEmptyModuleKey();
        testMultipleModuleAliases();
        testSharedModuleFunctionRegistry();
        testSharedRegistryAliasRemoval();
        testLastAliasRegistryCleanup();
        testModuleNamespaceRemoval();
        testUnknownModuleNamespaceRemoval();
        testModuleNamespaceReuse();
        testModuleConflictWithNativeAlias();
        testNativeAliasConflictWithModule();
        testModuleNamespaceIsolation();
        testModuleFunctionRegistryPreservation();
        testConstModuleNamespaceLookup();
        testDistinctModulesWithEmptyRegistries();
        testModuleEnvironmentRegistration();
        testUnknownModuleEnvironment();
        testNullModuleEnvironment();
        testModuleEnvironmentPreservation();
        testSharedModuleEnvironment();
        testModuleEnvironmentIsolation();
        testSharedEnvironmentAliasRemoval();
        testLastAliasEnvironmentCleanup();
        testModuleStatementsRegistration();
        testUnknownModuleStatements();
        testNullModuleStatements();
        testEmptyModuleStatements();
        testModuleStatementsPreservation();
        testSharedModuleStatements();
        testModuleStatementsIsolation();
        testSharedStatementsAliasRemoval();
        testLastAliasStatementsCleanup();
        testUnknownModuleState();
        testInitialModuleState();
        testModuleStateWithoutResources();
        testModuleStateWithoutEnvironment();
        testModuleStateWithoutStatements();
        testModuleStateTransition();
        testSharedModuleState();
        testModuleStateIsolation();
        testSharedStateAliasRemoval();
        testLastAliasStateCleanup();
        testLoadingModuleStateRecovery();
        testUnknownModuleRollback();
        testLoadingModuleRollback();
        testLoadedModuleRollbackProtection();
        testRepeatedModuleRollback();
        testRollbackMultipleAliases();
        testRollbackModuleIsolation();
        testRollbackEnvironmentCleanup();
        testRollbackStatementsCleanup();
        testModuleReloadAfterRollback();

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
