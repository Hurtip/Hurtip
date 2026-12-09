#include "hurtip/libraries/math.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace hurtip
{
namespace
{
void validateArgumentCount(const std::vector<RuntimeValue>& arguments, std::size_t expected,
                           const std::string& functionName)
{
    if (arguments.size() != expected)
    {
        throw std::runtime_error("Function '" + functionName + "' expects exactly " +
                                 std::to_string(expected) +
                                 (expected == 1 ? " argument" : " arguments"));
    }
}

double getNumericArgument(const std::vector<RuntimeValue>& arguments, std::size_t index,
                          const std::string& functionName, const std::string& expectedTypeMessage)
{
    const double* value = std::get_if<double>(&arguments[index]);

    if (!value)
    {
        throw std::runtime_error("Function '" + functionName + "' expects " + expectedTypeMessage);
    }

    return *value;
}
} // namespace

void registerMathLibrary(NativeRegistry& registry)
{
    NativeFunctionRegistry functions;

    functions.emplace("sum",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "sum");

                          const double first =
                              getNumericArgument(arguments, 0, "sum", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "sum", "numeric arguments");

                          return first + second;
                      });

    functions.emplace("sub",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "sub");

                          const double first =
                              getNumericArgument(arguments, 0, "sub", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "sub", "numeric arguments");

                          return first - second;
                      });

    functions.emplace("mul",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "mul");

                          const double first =
                              getNumericArgument(arguments, 0, "mul", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "mul", "numeric arguments");

                          return first * second;
                      });

    functions.emplace("div",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "div");

                          const double first =
                              getNumericArgument(arguments, 0, "div", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "div", "numeric arguments");

                          return first / second;
                      });

    functions.emplace("pow",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "pow");

                          const double first =
                              getNumericArgument(arguments, 0, "pow", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "pow", "numeric arguments");

                          return std::pow(first, second);
                      });

    functions.emplace("sin",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "sin");

                          const double value =
                              getNumericArgument(arguments, 0, "sin", "numeric argument");

                          return std::sin(value);
                      });

    functions.emplace("cos",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "cos");

                          const double value =
                              getNumericArgument(arguments, 0, "cos", "numeric argument");

                          return std::cos(value);
                      });

    functions.emplace("tan",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "tan");

                          const double value =
                              getNumericArgument(arguments, 0, "tan", "numeric argument");

                          return std::tan(value);
                      });

    functions.emplace("asin",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "asin");

                          const double value =
                              getNumericArgument(arguments, 0, "asin", "numeric argument");

                          return std::asin(value);
                      });

    functions.emplace("acos",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "acos");

                          const double value =
                              getNumericArgument(arguments, 0, "acos", "numeric argument");

                          return std::acos(value);
                      });

    functions.emplace("atan",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "atan");

                          const double value =
                              getNumericArgument(arguments, 0, "atan", "numeric argument");

                          return std::atan(value);
                      });

    functions.emplace("abs",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "abs");

                          const double value =
                              getNumericArgument(arguments, 0, "abs", "numeric argument");

                          return std::fabs(value);
                      });

    functions.emplace("inv",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "inv");

                          const double value =
                              getNumericArgument(arguments, 0, "inv", "numeric argument");

                          return 1.0 / value;
                      });

    functions.emplace("exp",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "exp");

                          const double value =
                              getNumericArgument(arguments, 0, "exp", "numeric argument");

                          return std::exp(value);
                      });

    functions.emplace("log10",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "log10");

                          const double value =
                              getNumericArgument(arguments, 0, "log10", "numeric argument");

                          return std::log10(value);
                      });

    functions.emplace("log",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "log");

                          const double value =
                              getNumericArgument(arguments, 0, "log", "numeric argument");

                          return std::log(value);
                      });

    functions.emplace("log2",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "log2");

                          const double value =
                              getNumericArgument(arguments, 0, "log2", "numeric argument");

                          return std::log2(value);
                      });

    functions.emplace("sqrt",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "sqrt");

                          const double value =
                              getNumericArgument(arguments, 0, "sqrt", "numeric argument");

                          return std::sqrt(value);
                      });

    functions.emplace("cbrt",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "cbrt");

                          const double value =
                              getNumericArgument(arguments, 0, "cbrt", "numeric argument");

                          return std::cbrt(value);
                      });

    functions.emplace("sinh",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "sinh");

                          const double value =
                              getNumericArgument(arguments, 0, "sinh", "numeric argument");

                          return std::sinh(value);
                      });

    functions.emplace("cosh",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "cosh");

                          const double value =
                              getNumericArgument(arguments, 0, "cosh", "numeric argument");

                          return std::cosh(value);
                      });

    functions.emplace("tanh",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "tanh");

                          const double value =
                              getNumericArgument(arguments, 0, "tanh", "numeric argument");

                          return std::tanh(value);
                      });

    functions.emplace("asinh",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "asinh");

                          const double value =
                              getNumericArgument(arguments, 0, "asinh", "numeric argument");

                          return std::asinh(value);
                      });

    functions.emplace("acosh",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "acosh");

                          const double value =
                              getNumericArgument(arguments, 0, "acosh", "numeric argument");

                          return std::acosh(value);
                      });

    functions.emplace("atanh",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "atanh");

                          const double value =
                              getNumericArgument(arguments, 0, "atanh", "numeric argument");

                          return std::atanh(value);
                      });

    functions.emplace("atan2",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "atan2");

                          const double first =
                              getNumericArgument(arguments, 0, "atan2", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "atan2", "numeric arguments");

                          return std::atan2(first, second);
                      });

    functions.emplace("floor",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "floor");

                          const double value =
                              getNumericArgument(arguments, 0, "floor", "numeric argument");

                          return std::floor(value);
                      });

    functions.emplace("ceil",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "ceil");

                          const double value =
                              getNumericArgument(arguments, 0, "ceil", "numeric argument");

                          return std::ceil(value);
                      });

    functions.emplace("mod",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "mod");

                          const double first =
                              getNumericArgument(arguments, 0, "mod", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "mod", "numeric arguments");

                          return std::fmod(first, second);
                      });

    functions.emplace("round",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "round");

                          const double value =
                              getNumericArgument(arguments, 0, "round", "numeric argument");

                          return std::round(value);
                      });

    functions.emplace("trunc",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "trunc");

                          const double value =
                              getNumericArgument(arguments, 0, "trunc", "numeric argument");

                          return std::trunc(value);
                      });

    functions.emplace("hypot",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "hypot");

                          const double first =
                              getNumericArgument(arguments, 0, "hypot", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "hypot", "numeric arguments");

                          return std::hypot(first, second);
                      });

    functions.emplace("logHypot",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 2, "logHypot");

                          const double first =
                              getNumericArgument(arguments, 0, "logHypot", "numeric arguments");

                          const double second =
                              getNumericArgument(arguments, 1, "logHypot", "numeric arguments");

                          const double a = std::fabs(first);
                          const double b = std::fabs(second);

                          if (std::isinf(a) || std::isinf(b))
                          {
                              return std::numeric_limits<double>::infinity();
                          }

                          if (std::isnan(a) || std::isnan(b))
                          {
                              return std::numeric_limits<double>::quiet_NaN();
                          }

                          const double high = std::max(a, b);
                          const double low = std::min(a, b);

                          if (high == 0.0)
                          {
                              return -std::numeric_limits<double>::infinity();
                          }

                          const double ratio = low / high;

                          return std::log(high) +
                                 0.5 * std::log1p(ratio * ratio);
                      });

    functions.emplace("sign",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          validateArgumentCount(arguments, 1, "sign");

                          const double value =
                              getNumericArgument(arguments, 0, "sign", "numeric argument");

                          if (std::isnan(value) || value == 0.0)
                          {
                              return value;
                          }

                          return value > 0.0 ? 1.0 : -1.0;
                      });

    functions.emplace("PI",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          if (arguments.size() != 0)
                          {
                              throw std::runtime_error("PI takes no arguments");
                          }

                          return 3.14159265358979323846;
                      });

    functions.emplace("E",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          if (arguments.size() != 0)
                          {
                              throw std::runtime_error("E takes no arguments");
                          }

                          return 2.71828182845904523;
                      });

    functions.emplace("PHI",
                      [](const std::vector<RuntimeValue>& arguments) -> RuntimeValue
                      {
                          if (arguments.size() != 0)
                          {
                              throw std::runtime_error("PHI takes no arguments");
                          }

                          return 1.61803398874989484;
                      });

    registry.registerLibrary("math", std::move(functions));
}
} // namespace hurtip
