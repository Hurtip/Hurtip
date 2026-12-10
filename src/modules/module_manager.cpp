#include "hurtip/modules/module_manager.hpp"

#include <stdexcept>
#include <utility>

namespace hurtip
{

ModuleManager::ModuleManager(NativeRegistry registry) : nativeRegistry(std::move(registry)) {}

void ModuleManager::registerNativeLibrary(const std::string& name, NativeFunctionRegistry functions)
{
    nativeRegistry.registerLibrary(name, std::move(functions));
}

bool ModuleManager::hasNativeLibrary(const std::string& name) const
{
    return nativeRegistry.hasLibrary(name);
}

const NativeFunction* ModuleManager::findNativeFunction(const std::string& libraryName,
                                                        const std::string& functionName) const
{
    return nativeRegistry.findFunction(libraryName, functionName);
}

bool ModuleManager::registerNativeAlias(const std::string& alias, const std::string& libraryName)
{
    if (alias.empty())
    {
        throw std::runtime_error("Native library alias cannot be empty");
    }

    if (!hasNativeLibrary(libraryName))
    {
        throw std::runtime_error("Unknown native library: " + libraryName);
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

const std::string* ModuleManager::findNativeAlias(const std::string& alias) const
{
    const auto existing = nativeAliases.find(alias);

    if (existing == nativeAliases.end())
    {
        return nullptr;
    }

    return &existing->second;
}

bool ModuleManager::hasNativeAlias(const std::string& alias) const
{
    return findNativeAlias(alias) != nullptr;
}

bool ModuleManager::registerModuleNamespace(const std::string& alias, const std::string& moduleKey,
                                            FunctionRegistry functions)
{
    if (alias.empty())
    {
        throw std::runtime_error("Module namespace alias cannot be empty");
    }

    if (moduleKey.empty())
    {
        throw std::runtime_error("Module key cannot be empty");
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
        modules.try_emplace(moduleKey, ModuleRecord{nullptr, nullptr, std::move(functions)});

    try
    {
        moduleNamespaces.emplace(alias, ModuleNamespace{moduleKey});
    }
    catch (...)
    {
        if (inserted)
        {
            modules.erase(registry);
        }

        throw;
    }

    return true;
}

bool ModuleManager::hasModuleNamespace(const std::string& alias) const
{
    return moduleNamespaces.find(alias) != moduleNamespaces.end();
}

FunctionRegistry* ModuleManager::findModuleNamespace(const std::string& alias)
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    const auto registry = modules.find(existing->second.moduleKey);

    if (registry == modules.end())
    {
        return nullptr;
    }

    return &registry->second.functions;
}

const FunctionRegistry* ModuleManager::findModuleNamespace(const std::string& alias) const
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    const auto registry = modules.find(existing->second.moduleKey);

    if (registry == modules.end())
    {
        return nullptr;
    }

    return &registry->second.functions;
}

const std::string* ModuleManager::findModuleKey(const std::string& alias) const
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return nullptr;
    }

    return &existing->second.moduleKey;
}

bool ModuleManager::setModuleEnvironment(const std::string& moduleKey,
                                         std::shared_ptr<Environment> environment)
{
    auto module = modules.find(moduleKey);

    if (module == modules.end() || !environment)
    {
        return false;
    }

    if (module->second.environment)
    {
        return false;
    }

    module->second.environment = std::move(environment);

    return true;
}

std::shared_ptr<Environment>
ModuleManager::findModuleEnvironment(const std::string& moduleKey) const
{
    const auto module = modules.find(moduleKey);

    if (module == modules.end())
    {
        return nullptr;
    }

    return module->second.environment;
}

bool ModuleManager::setModuleStatements(
    const std::string& moduleKey, std::unique_ptr<std::vector<std::unique_ptr<ASTNode>>> statements)
{
    auto module = modules.find(moduleKey);

    if (module == modules.end() || !statements)
    {
        return false;
    }

    if (module->second.statements)
    {
        return false;
    }

    module->second.statements = std::move(statements);

    return true;
}

const std::vector<std::unique_ptr<ASTNode>>*
ModuleManager::findModuleStatements(const std::string& moduleKey) const
{
    const auto module = modules.find(moduleKey);

    if (module == modules.end())
    {
        return nullptr;
    }

    return module->second.statements.get();
}

std::optional<ModuleState> ModuleManager::findModuleState(const std::string& moduleKey) const
{
    const auto module = modules.find(moduleKey);

    if (module == modules.end())
    {
        return std::nullopt;
    }

    return module->second.state;
}

bool ModuleManager::markModuleLoaded(const std::string& moduleKey)
{
    auto module = modules.find(moduleKey);

    if (module == modules.end())
    {
        return false;
    }

    auto& record = module->second;

    if (record.state != ModuleState::Loading || !record.environment || !record.statements)
    {
        return false;
    }

    record.state = ModuleState::Loaded;

    return true;
}

bool ModuleManager::rollbackModuleLoad(const std::string& moduleKey) noexcept
{
    const auto module = modules.find(moduleKey);

    if (module == modules.end() ||
        module->second.state != ModuleState::Loading)
    {
        return false;
    }

    for (auto entry = moduleNamespaces.begin();
         entry != moduleNamespaces.end();)
    {
        if (entry->second.moduleKey == module->first)
        {
            entry = moduleNamespaces.erase(entry);
        }
        else
        {
            ++entry;
        }
    }

    modules.erase(module);

    return true;
}

bool ModuleManager::removeModuleNamespace(const std::string& alias)
{
    const auto existing = moduleNamespaces.find(alias);

    if (existing == moduleNamespaces.end())
    {
        return false;
    }

    const auto registry = modules.find(existing->second.moduleKey);

    for (const auto& entry : moduleNamespaces)
    {
        if (entry.first != alias && entry.second.moduleKey == existing->second.moduleKey)
        {
            moduleNamespaces.erase(existing);
            return true;
        }
    }

    if (registry != modules.end())
    {
        modules.erase(registry);
    }

    moduleNamespaces.erase(existing);

    return true;
}

} // namespace hurtip
