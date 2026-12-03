
if(NOT DEFINED PROGRAM OR NOT DEFINED SOURCE)
    message(FATAL_ERROR "PROGRAM and SOURCE must be defined")
endif()

if(NOT EXISTS "${PROGRAM}")
    message(FATAL_ERROR "Hurtip executable not found: ${PROGRAM}")
endif()

if(NOT EXISTS "${SOURCE}")
    message(FATAL_ERROR "Test source not found: ${SOURCE}")
endif()

set(TEST_INPUT_ARGS)

if(DEFINED INPUT_FILE AND NOT INPUT_FILE STREQUAL "")
    if(NOT EXISTS "${INPUT_FILE}")
        message(FATAL_ERROR "Test input file not found: ${INPUT_FILE}")
    endif()

    list(APPEND TEST_INPUT_ARGS INPUT_FILE "${INPUT_FILE}")
endif()

execute_process(
    COMMAND "${PROGRAM}" "${SOURCE}"
    ${TEST_INPUT_ARGS}
    TIMEOUT 10
    RESULT_VARIABLE TEST_RESULT
    OUTPUT_VARIABLE TEST_OUTPUT
    ERROR_VARIABLE TEST_ERROR
)

if(NOT "${TEST_RESULT}" MATCHES "^[0-9]+$")
    message(FATAL_ERROR
        "Test process failed: ${TEST_RESULT}"
    )
endif()

set(TEST_COMBINED_OUTPUT "${TEST_OUTPUT}${TEST_ERROR}")

if(DEFINED EXPECTED_ERROR AND NOT EXPECTED_ERROR STREQUAL "")
    if(TEST_RESULT EQUAL 0)
        message(FATAL_ERROR
            "Expected the program to fail, but it succeeded.\n"
            "Source: ${SOURCE}\n"
            "Output:\n${TEST_COMBINED_OUTPUT}"
        )
    endif()

    string(FIND
        "${TEST_COMBINED_OUTPUT}"
        "${EXPECTED_ERROR}"
        ERROR_POSITION
    )

    if(ERROR_POSITION EQUAL -1)
        message(FATAL_ERROR
            "Expected error message not found.\n"
            "Expected: ${EXPECTED_ERROR}\n"
            "Actual output:\n${TEST_COMBINED_OUTPUT}"
        )
    endif()

    message(STATUS "Expected error detected: ${EXPECTED_ERROR}")

else()
    if(NOT TEST_RESULT EQUAL 0)
        message(FATAL_ERROR
            "Program execution failed.\n"
            "Source: ${SOURCE}\n"
            "Exit code: ${TEST_RESULT}\n"
            "Output:\n${TEST_COMBINED_OUTPUT}"
        )
    endif()

    if(EXACT_OUTPUT)
        string(HEX "${TEST_OUTPUT}" ACTUAL_OUTPUT)
        set(EXPECTED_OUTPUT_STRIPPED "${EXPECTED_OUTPUT}")
    else()
        string(STRIP "${TEST_OUTPUT}" ACTUAL_OUTPUT)
        string(STRIP "${EXPECTED_OUTPUT}" EXPECTED_OUTPUT_STRIPPED)
    endif()

    if(NUMERIC_COMPARISON)
        find_package(Python3 REQUIRED COMPONENTS Interpreter)

        execute_process(
            COMMAND
                "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_LIST_DIR}/compare_numeric.py"
                "${ACTUAL_OUTPUT}"
                "${EXPECTED_OUTPUT_STRIPPED}"
            RESULT_VARIABLE COMPARE_RESULT
            OUTPUT_VARIABLE COMPARE_OUTPUT
            ERROR_VARIABLE COMPARE_ERROR
        )

        if(NOT "${COMPARE_RESULT}" STREQUAL "0")
            message(FATAL_ERROR
                "Numeric output does not match expected result.\n"
                "Source: ${SOURCE}\n"
                "${COMPARE_OUTPUT}\n"
                "${COMPARE_ERROR}"
            )
        endif()

    elseif(NOT ACTUAL_OUTPUT STREQUAL EXPECTED_OUTPUT_STRIPPED)
        message(FATAL_ERROR
            "Output does not match expected result.\n"
            "Source: ${SOURCE}\n"
            "Expected:\n${EXPECTED_OUTPUT_STRIPPED}\n"
            "Actual:\n${ACTUAL_OUTPUT}"
        )
    endif()

    message(STATUS "Output matches expected result")
endif()
