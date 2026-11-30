#include "hurtip/modules/module_manager.hpp"

#include <stdexcept>
#include <utility>

namespace hurtip
{

ModuleManager::ModuleManager(NativeRegistry registry)
    : nativeRegistry(std::move(registry))
{
}

void ModuleManager::registerNativeLibrary(
    const std::string& name,
    NativeFunctionRegistry functions)
{
    nativeRegistry.registerLibrary(
        name,
        std::move(functions));
}

bool ModuleManager::hasNativeLibrary(
    const std::string& name) const
{
    return nativeRegistry.hasLibrary(name);
}

const NativeFunction* ModuleManager::findNativeFunction(
    const std::string& libraryName,
    const std::string& functionName) const
{
    return nativeRegistry.findFunction(
        libraryName,
        functionName);
}

bool ModuleManager::registerNativeAlias(
    const std::string& alias,
    const std::string& libraryName)
{
    if (alias.empty())
    {
        throw std::runtime_error(
            "Native library alias cannot be empty");
    }

    if (!hasNativeLibrary(libraryName))
    {
        throw std::runtime_error(
            "Unknown native library: " + libraryName);
    }

    if (hasModuleNamespace(alias))
    {
        return false;
    }

    const auto existing = nativeAliases.find(alias);

    if (existing != nativeAliases.end())
    {
        return existing->second == libraryName;
    }

    nativeAliases.emplace(alias, libraryName);

    return true;
}

const std::string* ModuleManager::findNativeAlias(
    const std::string& alias) const
{
    const auto existing = nativeAliases.find(alias);

    if (existing == nativeAliases.end())
    {
        return nullptr;
    }

    return &existing->second;
}

bool ModuleManager::hasNativeAlias(
    const std::string& alias) const
{
    return findNativeAlias(alias) != nullptr;
}

bool ModuleManager::registerModuleNamespace(
    const std::string& alias,
    const std::string& moduleKey,
    FunctionRegistry functions)
{
    if (alias.empty())
    {
        throw std::runtime_error(
            "Module namespace alias cannot be empty");
    }

    if (moduleKey.empty())
    {
        throw std::runtime_error(
            "Module key cannot be empty");
    }

    if (hasNativeAlias(alias))
    {
        return false;
    }

    const auto existing = moduleNamespaces.find(alias);

    if (existing != moduleNamespaces.end())
    {
        return existing->second.moduleKey == moduleKey;
    }

    moduleNamespaces.emplace(
        alias,
        ModuleNamespace{
            moduleKey,
            std::move(functions)
        });

    return true;
}

bool ModuleManager::hasModuleNamespace(
    const std::string& alias) const
{
    return moduleNamespaces.find(alias) != moduleNamespaces.end();
}

FunctionRegistry* ModuleManager::findModuleNamespace(
    const std::string& alias)
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    return &existing->second.functions;
}

const FunctionRegistry* ModuleManager::findModuleNamespace(
    const std::string& alias) const
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    return &existing->second.functions;
}

const std::string* ModuleManager::findModuleKey(
    const std::string& alias) const
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    return &existing->second.moduleKey;
}

bool ModuleManager::removeModuleNamespace(
    const std::string& alias)
{
    return moduleNamespaces.erase(alias) != 0;
}

} // namespace hurtip
