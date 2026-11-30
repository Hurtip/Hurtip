#include "hurtip/modules/module_manager.hpp"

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

} // namespace hurtip
