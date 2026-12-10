
#include "hurtip/libraries/types.hpp"

#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace hurtip
{
namespace
{
const RuntimeValue& requireSingleArgument(const std::vector<RuntimeValue>& arguments,
                                          const char* functionName)
{
    if (arguments.size() != 1)
    {
        throw std::runtime_error(std::string{"Function '"} + functionName +
                                 "' expects exactly 1 argument");
    }

    return arguments[0];
}
} // namespace

void registerTypesLibrary(Interpreter& interpreter)
{
    Interpreter::NativeFunctionRegistry functions;

    functions.emplace("typeof",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          const auto& value = requireSingleArgument(arguments, "typeof");

                          if (std::holds_alternative<double>(value))
                          {
                              return std::string{"number"};
                          }

                          if (std::holds_alternative<std::string>(value))
                          {
                              return std::string{"string"};
                          }

                          if (std::holds_alternative<bool>(value))
                          {
                              return std::string{"boolean"};
                          }

                          if (std::holds_alternative<std::shared_ptr<ArrayValue>>(value))
                          {
                              return std::string{"array"};
                          }

                          return std::string{"unknown"};
                      });

    functions.emplace(
        "isNumber", [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
        { return std::holds_alternative<double>(requireSingleArgument(arguments, "isNumber")); });

    functions.emplace("isString",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          return std::holds_alternative<std::string>(
                              requireSingleArgument(arguments, "isString"));
                      });

    functions.emplace(
        "isBoolean", [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
        { return std::holds_alternative<bool>(requireSingleArgument(arguments, "isBoolean")); });

    functions.emplace("isArray",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          return std::holds_alternative<std::shared_ptr<ArrayValue>>(
                              requireSingleArgument(arguments, "isArray"));
                      });

    functions.emplace("isNaN",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          const auto* value =
                              std::get_if<double>(&requireSingleArgument(arguments, "isNaN"));

                          return value != nullptr && std::isnan(*value);
                      });

    functions.emplace("isInfinity",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          const auto* value =
                              std::get_if<double>(&requireSingleArgument(arguments, "isInfinity"));

                          return value != nullptr && std::isinf(*value);
                      });

    functions.emplace("isFinite",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          const auto* value =
                              std::get_if<double>(&requireSingleArgument(arguments, "isFinite"));

                          return value != nullptr && std::isfinite(*value);
                      });

    interpreter.registerLibrary("types", std::move(functions));
}
} // namespace hurtip
