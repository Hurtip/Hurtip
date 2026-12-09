
#include "hurtip/interpreter/interpreter.hpp"
#include "hurtip/lexer/lexer.hpp"
#include "hurtip/parser/parser.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <system_error>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{

    class TemporaryDirectory
    {
    public:
        TemporaryDirectory()
        {
            const auto base =
                std::filesystem::temp_directory_path();

            const auto timestamp =
                std::chrono::steady_clock::now()
                    .time_since_epoch().count();

            for (int attempt = 0; attempt < 100; ++attempt)
            {
                const auto candidate =
                    base / (
                        "hurtip-recovery-" +
                        std::to_string(timestamp) + "-" +
                        std::to_string(attempt));

                if (std::filesystem::create_directory(candidate))
                {
                    directory = candidate;
                    return;
                }
            }

            throw std::runtime_error(
                "Could not create temporary test directory");
        }

        ~TemporaryDirectory()
        {
            std::error_code error;
            std::filesystem::remove_all(directory, error);
        }

        TemporaryDirectory(const TemporaryDirectory&) = delete;

        TemporaryDirectory& operator=(
            const TemporaryDirectory&) = delete;

        const std::filesystem::path& path() const
        {
            return directory;
        }

    private:
        std::filesystem::path directory;
    };

    void writeModule(
        const std::filesystem::path& path,
        const std::string& source)
    {
        std::ofstream file(path, std::ios::trunc);

        if (!file)
        {
            throw std::runtime_error(
                "Could not open temporary module");
        }

        file << source;
        file.close();

        if (!file)
        {
            throw std::runtime_error(
                "Could not write temporary module");
        }
    }

    void runProgram(
        hurtip::Interpreter &interpreter,
        const std::string &source,
        const std::filesystem::path &sourcePath)
    {
        hurtip::Lexer lexer(source);
        const auto tokens = lexer.tokenize();

        hurtip::Parser parser(tokens);
        auto statements = parser.parse();

        interpreter.interpret(statements, sourcePath);
    }

    void expectOutput(
        hurtip::Interpreter &interpreter,
        const std::string &source,
        const std::filesystem::path &sourcePath,
        const std::string &expected)
    {
        std::ostringstream output;
        auto *previousBuffer = std::cout.rdbuf(output.rdbuf());

        try
        {
            runProgram(interpreter, source, sourcePath);
        }
        catch (...)
        {
            std::cout.rdbuf(previousBuffer);
            throw;
        }

        std::cout.rdbuf(previousBuffer);

        if (output.str() != expected)
        {
            throw std::runtime_error(
                "Unexpected output. Expected: " + expected +
                "Actual: " + output.str());
        }
    }

    std::string expectFailure(
        hurtip::Interpreter &interpreter,
        const std::string &source,
        const std::filesystem::path &sourcePath)
    {
        try
        {
            runProgram(interpreter, source, sourcePath);
        }
        catch (const std::exception &error)
        {
            return error.what();
        }

        throw std::runtime_error(
            "Expected the program to fail, but it succeeded.");
    }
}

int main()
{
    try
    {
        const std::filesystem::path projectDirectory =
            HURTIP_PROJECT_SOURCE_DIR;

        const std::filesystem::path sourcePath =
            projectDirectory /
            "tests/modules/modules/errors/recovery_test.hurtip";

        hurtip::Interpreter interpreter;

        const std::string failingSource =
            "load \"runtime_failure.hurtip\" as failed\n";

        // First attempt: the module fails during execution.
        const std::string firstError = expectFailure(
            interpreter,
            failingSource,
            sourcePath);

        if (firstError.find(
                "Undefined variable: undefined_variable") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected first error: " + firstError);
        }

        // The failed namespace must have been removed.
        const std::string namespaceError = expectFailure(
            interpreter,
            "failed.temporary()\n",
            sourcePath);

        if (namespaceError.find("Unknown namespace: failed") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected namespace error: " + namespaceError);
        }

        // Failed module functions must not leak into the global registry.
        const std::string globalFunctionError = expectFailure(
            interpreter,
            "temporary()\n",
            sourcePath);

        if (globalFunctionError.find("Unknown function: temporary") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected global function error: " + globalFunctionError);
        }

        // Second attempt: the same alias must be available again.
        const std::string secondError = expectFailure(
            interpreter,
            failingSource,
            sourcePath);

        if (secondError.find(
                "Undefined variable: undefined_variable") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected second error: " + secondError);
        }

        // Third attempt: load a valid module using the same alias.
        const std::string validSource =
            "load \"../state/counter.hurtip\" as failed\n"
            "failed.increment()\n";

        runProgram(interpreter, validSource, sourcePath);

        // Scenario 1: failed functions must not survive alias reuse.
        const std::string functionError = expectFailure(
            interpreter,
            "failed.temporary()\n",
            sourcePath);

        if (functionError.find(
                "Unknown function 'temporary' in namespace 'failed'") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected function error: " + functionError);
        }

        std::cout << "[PASS] Failed function removal\n";

        // Use an independent interpreter for the remaining scenarios.
        hurtip::Interpreter recoveryInterpreter;

        // Initialize a valid module before triggering a failure.
        expectOutput(
            recoveryInterpreter,
            "load \"../state/counter.hurtip\" as stable\n"
            "view(stable.increment())\n",
            sourcePath,
            "1\n");

        expectFailure(
            recoveryInterpreter,
            failingSource,
            sourcePath);

        // Scenario 2: previously loaded modules must remain accessible.
        // Scenario 3: their persistent state must remain intact.
        expectOutput(
            recoveryInterpreter,
            "view(stable.increment())\n",
            sourcePath,
            "2\n");

        std::cout << "[PASS] Previously loaded module preservation\n";
        std::cout << "[PASS] Persistent module state preservation\n";

        // Scenario 4: recover after a nested module fails.
        const std::string nestedSource =
            "load \"nested_runtime_failure.hurtip\" as parent\n";

        for (int attempt = 0; attempt < 2; ++attempt)
        {
            const std::string error = expectFailure(
                recoveryInterpreter,
                nestedSource,
                sourcePath);

            if (error.find("Undefined variable: undefined_variable") ==
                std::string::npos)
            {
                throw std::runtime_error(
                    "Unexpected nested failure: " + error);
            }
        }

        // Both failed namespaces must have been removed.
        const std::string parentError = expectFailure(
            recoveryInterpreter,
            "parent.temporaryParent()\n",
            sourcePath);

        if (parentError.find("Unknown namespace: parent") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected parent namespace error: " + parentError);
        }

        const std::string nestedError = expectFailure(
            recoveryInterpreter,
            "nested_failed.temporary()\n",
            sourcePath);

        if (nestedError.find("Unknown namespace: nested_failed") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected nested namespace error: " + nestedError);
        }

        // Both failed namespaces must be reusable.
        expectOutput(
            recoveryInterpreter,
            "load \"../state/counter.hurtip\" as parent\n"
            "load \"../state/counter.hurtip\" as nested_failed\n"
            "view(parent.increment())\n"
            "view(nested_failed.increment())\n",
            sourcePath,
            "3\n4\n");

        std::cout << "[PASS] Nested module failure recovery\n";

        // Scenario 5: a successful dependency must survive parent failure.
        expectOutput(
            recoveryInterpreter,
            "view(dependency.add(10, 5))\n",
            sourcePath,
            "15\n");

        expectOutput(
            recoveryInterpreter,
            "load \"../nested/helpers/calculator.hurtip\" as dependency_again\n"
            "view(dependency_again.add(20, 30))\n",
            sourcePath,
            "50\n");

        std::cout << "[PASS] Successful dependency preservation\n";


        // Scenario 6: recover after dynamic function registration.
        const std::string dynamicSource =
            "load \"dynamic_runtime_failure.hurtip\" as dynamic_failed\n";

        for (int attempt = 0; attempt < 2; ++attempt)
        {
            const std::string error = expectFailure(
                recoveryInterpreter,
                dynamicSource,
                sourcePath);

            if (error.find(
                    "Undefined variable: undefined_dynamic_variable") ==
                std::string::npos)
            {
                throw std::runtime_error(
                    "Unexpected dynamic module failure: " + error);
            }

            const std::string namespaceError = expectFailure(
                recoveryInterpreter,
                "dynamic_failed.temporaryDynamic()\n",
                sourcePath);

            if (namespaceError.find(
                    "Unknown namespace: dynamic_failed") ==
                std::string::npos)
            {
                throw std::runtime_error(
                    "Dynamic namespace cleanup failed: " + namespaceError);
            }

            const std::string globalError = expectFailure(
                recoveryInterpreter,
                "temporaryDynamic()\n",
                sourcePath);

            if (globalError.find(
                    "Unknown function: temporaryDynamic") ==
                std::string::npos)
            {
                throw std::runtime_error(
                    "Dynamic function leaked globally: " + globalError);
            }
        }

        // Reuse the failed alias with a valid dynamic module.
        expectOutput(
            recoveryInterpreter,
            "load \"../dynamic_functions/dynamic.hurtip\" as dynamic_failed\n"
            "dynamic_failed.initialize()\n"
            "view(dynamic_failed.answer())\n",
            sourcePath,
            "42\n");

        const std::string staleFunctionError = expectFailure(
            recoveryInterpreter,
            "dynamic_failed.temporaryDynamic()\n",
            sourcePath);

        if (staleFunctionError.find(
                "Unknown function 'temporaryDynamic'") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Stale dynamic function survived: " + staleFunctionError);
        }

        // Previously loaded modules must remain callable.
        expectOutput(
            recoveryInterpreter,
            "view(stable.increment())\n"
            "view(dependency.add(10, 20))\n",
            sourcePath,
            "5\n30\n");

        std::cout << "[PASS] Dynamic function failure recovery\n";


        // Scenario 7: reload the same module after correcting its source.
        TemporaryDirectory temporaryDirectory;

        const auto retryModulePath =
            temporaryDirectory.path() / "retry.hurtip";

        const auto retrySourcePath =
            temporaryDirectory.path() / "main.hurtip";

        hurtip::Interpreter retryInterpreter;

        writeModule(
            retryModulePath,
            "create value = 100\n"
            "function obsolete()\n"
            "{\n"
            "    return value\n"
            "}\n"
            "view(undefined_retry_variable)\n");

        const std::string retrySource =
            "load \"retry.hurtip\" as retry\n";

        const std::string retryError = expectFailure(
            retryInterpreter,
            retrySource,
            retrySourcePath);

        if (retryError.find(
                "Undefined variable: undefined_retry_variable") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Unexpected retry failure: " + retryError);
        }

        // Correct the same file without changing its path or alias.
        writeModule(
            retryModulePath,
            "create value = 42\n"
            "function answer()\n"
            "{\n"
            "    return value\n"
            "}\n"
            "function increment()\n"
            "{\n"
            "    value = value + 1\n"
            "    return value\n"
            "}\n");

        expectOutput(
            retryInterpreter,
            retrySource +
            "view(retry.answer())\n"
            "view(retry.increment())\n",
            retrySourcePath,
            "42\n43\n");

        // Functions from the destroyed AST must not survive.
        const std::string obsoleteError = expectFailure(
            retryInterpreter,
            "retry.obsolete()\n",
            retrySourcePath);

        if (obsoleteError.find(
                "Unknown function 'obsolete' in namespace 'retry'") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Obsolete function survived reload: " + obsoleteError);
        }

        // A new alias must share the successfully recovered module.
        expectOutput(
            retryInterpreter,
            "load \"retry.hurtip\" as recovered\n"
            "view(recovered.answer())\n"
            "view(recovered.increment())\n"
            "view(retry.answer())\n",
            retrySourcePath,
            "43\n44\n44\n");

        std::cout << "[PASS] Same module reload after failure\n";

        std::cout << "Module recovery test passed.\n";
        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "Module recovery test failed: "
                  << error.what() << '\n';

        return 1;
    }
}
