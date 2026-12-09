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

    const auto [registry, inserted] =
        moduleFunctions.try_emplace(
            moduleKey,
            std::move(functions));

    try
    {
        moduleNamespaces.emplace(
            alias,
            ModuleNamespace{moduleKey});
    }
    catch (...)
    {
        if (inserted)
        {
            moduleFunctions.erase(registry);
        }

        throw;
    }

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

    const auto registry =
        moduleFunctions.find(existing->second.moduleKey);

    if (registry == moduleFunctions.end())
    {
        return nullptr;
    }

    return &registry->second;
}

const FunctionRegistry* ModuleManager::findModuleNamespace(
    const std::string& alias) const
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    const auto registry =
        moduleFunctions.find(existing->second.moduleKey);

    if (registry == moduleFunctions.end())
    {
        return nullptr;
    }

    return &registry->second;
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
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return false;
    }

    const auto registry =
        moduleFunctions.find(existing->second.moduleKey);

    for (const auto& entry : moduleNamespaces)
    {
        if (entry.first != alias &&
            entry.second.moduleKey == existing->second.moduleKey)
        {
            moduleNamespaces.erase(existing);
            return true;
        }
    }

    if (registry != moduleFunctions.end())
    {
        moduleFunctions.erase(registry);
    }

    moduleNamespaces.erase(existing);

    return true;
}

} // namespace hurtip
