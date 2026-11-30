
#include "hurtip/modules/native_registry.hpp"

#include <stdexcept>
#include <utility>

namespace hurtip
{

void NativeRegistry::registerLibrary(const std::string& name, NativeFunctionRegistry functions)
{
    if (name.empty())
    {
        throw std::runtime_error("Library name cannot be empty");
    }

    if (functions.empty())
    {
        throw std::runtime_error("Library cannot be empty: " + name);
    }

    for (const auto& function : functions)
    {
        if (function.first.empty() || !function.second)
        {
            throw std::runtime_error("Invalid native function in library: " + name);
        }
    }

    if (hasLibrary(name))
    {
        throw std::runtime_error("Library already registered: " + name);
    }

    libraries.emplace(name, std::move(functions));
}

bool NativeRegistry::hasLibrary(const std::string& name) const
{
    return libraries.find(name) != libraries.end();
}

const NativeFunctionRegistry* NativeRegistry::findLibrary(const std::string& name) const
{
    const auto it = libraries.find(name);

    if (it == libraries.end())
    {
        return nullptr;
    }

    return &it->second;
}

const NativeFunction* NativeRegistry::findFunction(const std::string& libraryName,
                                                   const std::string& functionName) const
{
    const auto* library = findLibrary(libraryName);

    if (!library)
    {
        return nullptr;
    }

    const auto it = library->find(functionName);

    if (it == library->end())
    {
        return nullptr;
    }

    return &it->second;
}

} // namespace hurtip
