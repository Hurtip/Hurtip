#include "hurtip/interpreter/interpreter.hpp"
#include "hurtip/lexer/lexer.hpp"
#include "hurtip/parser/parser.hpp"

#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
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

        hurtip::Interpreter first;
        hurtip::Interpreter second;

        // Scenario 1: load the same module in independent interpreters.
        const std::string counterSource =
            "load \"../state/counter.hurtip\" as counter\n";

        expectOutput(
            first,
            counterSource +
            "view(counter.increment())\n",
            sourcePath,
            "1\n");

        expectOutput(
            second,
            counterSource +
            "view(counter.increment())\n",
            sourcePath,
            "1\n");

        std::cout << "[PASS] Independent module loading\n";

        // Scenario 2: persistent environments must remain independent.
        expectOutput(
            first,
            "view(counter.increment())\n"
            "view(counter.increment())\n",
            sourcePath,
            "2\n3\n");

        expectOutput(
            second,
            "view(counter.increment())\n",
            sourcePath,
            "2\n");

        std::cout << "[PASS] Persistent environment isolation\n";


        // Scenario 3: dynamic function registries must remain independent.
        const std::string dynamicSource =
            "load \"../dynamic_functions/dynamic.hurtip\" as dynamic\n";

        runProgram(first, dynamicSource, sourcePath);
        runProgram(second, dynamicSource, sourcePath);

        expectOutput(
            first,
            "dynamic.initialize()\n"
            "view(dynamic.answer())\n",
            sourcePath,
            "42\n");

        const std::string functionError = expectFailure(
            second,
            "dynamic.answer()\n",
            sourcePath);

        if (functionError.find(
                "Unknown function 'answer' in namespace 'dynamic'") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Dynamic function isolation failed: " + functionError);
        }

        expectOutput(
            second,
            "dynamic.initialize()\n"
            "view(dynamic.answer())\n",
            sourcePath,
            "42\n");

        expectOutput(
            first,
            "view(dynamic.answer())\n",
            sourcePath,
            "42\n");

        std::cout << "[PASS] Dynamic function registry isolation\n";

        // Scenario 4: aliases must remain independent.
        expectOutput(
            first,
            "load \"../state/counter.hurtip\" as shared\n"
            "view(shared.increment())\n",
            sourcePath,
            "4\n");

        const std::string aliasError = expectFailure(
            second,
            "shared.increment()\n",
            sourcePath);

        if (aliasError.find("Unknown namespace: shared") ==
            std::string::npos)
        {
            throw std::runtime_error(
                "Namespace isolation failed: " + aliasError);
        }

        expectOutput(
            second,
            "load \"../dynamic_functions/dynamic.hurtip\" as shared\n"
            "view(shared.answer())\n",
            sourcePath,
            "42\n");

        expectOutput(
            first,
            "view(shared.increment())\n",
            sourcePath,
            "5\n");

        expectOutput(
            second,
            "view(counter.increment())\n",
            sourcePath,
            "3\n");

        std::cout << "[PASS] Module alias isolation\n";


        // Scenario 5: rollback must not affect other interpreters.
        {
            hurtip::Interpreter temporary;

            const std::string rollbackError = expectFailure(
                temporary,
                "load \"runtime_failure.hurtip\" as shared\n",
                sourcePath);

            if (rollbackError.find(
                    "Undefined variable: undefined_variable") ==
                std::string::npos)
            {
                throw std::runtime_error(
                    "Unexpected rollback failure: " + rollbackError);
            }

            const std::string cleanupError = expectFailure(
                temporary,
                "shared.temporary()\n",
                sourcePath);

            if (cleanupError.find("Unknown namespace: shared") ==
                std::string::npos)
            {
                throw std::runtime_error(
                    "Rollback cleanup failed: " + cleanupError);
            }

            expectOutput(
                first,
                "view(shared.increment())\n",
                sourcePath,
                "6\n");

            expectOutput(
                second,
                "view(shared.answer())\n"
                "view(counter.increment())\n",
                sourcePath,
                "42\n4\n");

            // The failed alias must be reusable in this interpreter.
            expectOutput(
                temporary,
                "load \"../state/counter.hurtip\" as shared\n"
                "view(shared.increment())\n",
                sourcePath,
                "1\n");

            expectOutput(
                temporary,
                dynamicSource +
                "dynamic.initialize()\n"
                "view(dynamic.answer())\n",
                sourcePath,
                "42\n");

            std::cout << "[PASS] Cross-interpreter rollback isolation\n";
        }

        // Scenario 6: destroying an interpreter must preserve the others.
        expectOutput(
            first,
            "view(counter.increment())\n"
            "view(dynamic.answer())\n",
            sourcePath,
            "7\n42\n");

        expectOutput(
            second,
            "view(counter.increment())\n"
            "view(shared.answer())\n"
            "view(dynamic.answer())\n",
            sourcePath,
            "5\n42\n42\n");

        std::cout << "[PASS] Independent interpreter destruction\n";

        std::cout << "Module isolation test passed.\n";
        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "Module isolation test failed: "
                  << error.what() << '\n';

        return 1;
    }
}
