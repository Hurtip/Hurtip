
# Testes automatizados da Hurtip

set(HURTIP_TEST_RUNNER
    "${CMAKE_CURRENT_SOURCE_DIR}/run_test.cmake"
)

function(add_hurtip_success_test test_name source_file expected_output)
    cmake_parse_arguments(TEST "NUMERIC_COMPARISON;EXACT_OUTPUT" "INPUT_FILE" "" ${ARGN})

    set(input_file "")

    if(TEST_INPUT_FILE)
        set(input_file "${PROJECT_SOURCE_DIR}/${TEST_INPUT_FILE}")
    endif()

    if(TEST_EXACT_OUTPUT)
        string(HEX "${expected_output}" expected_output)
    endif()

    if(TEST_NUMERIC_COMPARISON)
        find_package(Python3 REQUIRED COMPONENTS Interpreter)
    endif()

    add_test(
        NAME ${test_name}
        COMMAND
            ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:hurtip>"
            "-DSOURCE=${PROJECT_SOURCE_DIR}/${source_file}"
            "-DEXPECTED_OUTPUT=${expected_output}"
            "-DEXPECTED_ERROR="
            "-DNUMERIC_COMPARISON=${TEST_NUMERIC_COMPARISON}"
            "-DEXACT_OUTPUT=${TEST_EXACT_OUTPUT}"
            "-DINPUT_FILE=${input_file}"
            "-DPYTHON_EXECUTABLE=${Python3_EXECUTABLE}"
            -P "${HURTIP_TEST_RUNNER}"
    )
endfunction()

function(add_hurtip_error_test test_name source_file expected_error)
    cmake_parse_arguments(TEST "" "INPUT_FILE" "" ${ARGN})

    set(input_file "")

    if(TEST_INPUT_FILE)
        set(input_file "${PROJECT_SOURCE_DIR}/${TEST_INPUT_FILE}")
    endif()

    add_test(
        NAME ${test_name}
        COMMAND
            ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:hurtip>"
            "-DSOURCE=${PROJECT_SOURCE_DIR}/${source_file}"
            "-DEXPECTED_OUTPUT="
            "-DEXPECTED_ERROR=${expected_error}"
            "-DINPUT_FILE=${input_file}"
            -P "${HURTIP_TEST_RUNNER}"
    )
endfunction()

# Infrastructure

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_test(
    NAME infrastructure_compare_numeric
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/compare_numeric_test.py"
)

# Environment

add_hurtip_success_test(
    environment
    tests/environment/environment_test.hurtip
    [=[20
10
30]=]
)

# Precision

add_hurtip_success_test(
    double_output_precision
    tests/precision/precision_test.hurtip
    [=[2.9999989999999999
2.9999989999999999
0.33333333333333331]=]
)

add_hurtip_success_test(
    numeric_output_special_values
    tests/precision/numeric_output_special_values_test.hurtip
    [=[nan
nan
nan
nan
inf
-inf
0
-0
0.30000000000000004
1e+308
9.9999999999999991e-309
4.9406564584124654e-324
[nan, inf, -inf, 0, -0]
[[nan, inf], [-inf, -0]]
true
false
Hurtip
[true, false, Hurtip, nan]]=]
)

# Operators

add_hurtip_success_test(
    operators_division_special_values
    tests/operators/edge_cases/division_special_values_test.hurtip
    [=[5
inf
-inf
nan
-inf
inf
0
-0
nan
nan]=]
    NUMERIC_COMPARISON
)


add_hurtip_success_test(
    operators_arithmetic_special_values
    tests/operators/edge_cases/arithmetic_special_values_test.hurtip
    [=[nan
nan
nan
nan
nan
nan
nan
nan
nan
nan
nan
nan
inf
-inf
inf
-inf
nan
nan
nan
inf
-inf
nan
nan
nan
inf
-inf
inf
inf
-inf
nan
nan
0
-0
-0
0
inf
-inf
-0
-0
0
-0
-0
0]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    operators_comparison_special_values
    tests/operators/edge_cases/comparison_special_values_test.hurtip
    [=[false
true
false
false
false
false
false
true
false
false
false
false
false
true
false
false
false
false
false
true
false
false
false
false
true
false
false
true
true
true
true
true
true
true
true
false
false
false
true
true
NaN detected successfully
Infinity comparison successful]=]
)

add_hurtip_success_test(
    operators_unary_special_values
    tests/operators/edge_cases/unary_special_values_test.hurtip
    [=[nan
nan
inf
-inf
-inf
inf
-0
0
0
-0
nan
nan
inf
inf
-inf
-inf
1
1]=]
    NUMERIC_COMPARISON
)

# Functions

add_hurtip_success_test(
    nested_functions
    tests/functions/nested/nested_functions_test.hurtip
    [=[30
30
10]=]
)

add_hurtip_success_test(
    recursion
    tests/functions/recursion/recursion_test.hurtip
    [=[120]=]
)

add_hurtip_success_test(
    recursion_scope
    tests/functions/recursion/recursion_scope_test.hurtip
    [=[15]=]
)

add_hurtip_success_test(
    module_system
    tests/modules/module_test.hurtip
    [=[30
60]=]
)

# Modules

add_hurtip_success_test(
    module_variable_isolation
    tests/modules/modules/isolation/isolation_test.hurtip
    [=[First
Second]=]
)

add_hurtip_success_test(
    module_state_persistence
    tests/modules/modules/state/state_test.hurtip
    [=[1
2
3]=]
)

add_hurtip_success_test(
    module_alias_shared_state
    tests/modules/modules/state/alias_test.hurtip
    [=[1
2
3]=]
)

# Dynamic module function registries

add_hurtip_success_test(
    module_dynamic_function_shared_aliases
    tests/modules/modules/dynamic_functions/shared_aliases_test.hurtip
    [=[42
42]=]
)

add_hurtip_error_test(
    module_dynamic_function_duplicate
    tests/modules/modules/dynamic_functions/duplicate_test.hurtip
    "Function already declared: answer"
)

add_hurtip_success_test(
    module_dynamic_function_isolation
    tests/modules/modules/dynamic_functions/isolation_test.hurtip
    [=[42
42
100]=]
)

add_hurtip_success_test(
    module_nested_loading
    tests/modules/modules/nested/nested_test.hurtip
    [=[15
50]=]
)

add_hurtip_error_test(
    module_circular_dependency
    tests/modules/modules/circular/circular_test.hurtip
    "Circular module dependency:"
)

add_hurtip_error_test(
    module_missing_dependency
    tests/modules/modules/errors/missing_dependency_test.hurtip
    "Could not open module:"
)

# Native imports - Math

add_hurtip_success_test(
    math_import
    tests/import/math/valid/integration/math_import_test.hurtip
    [=[30]=]
)

add_hurtip_success_test(
    math_alias
    tests/import/math/valid/integration/math_alias_test.hurtip
    [=[30]=]
)

add_hurtip_success_test(
    math_behavior
    tests/import/math/valid/integration/math_behavior_test.hurtip
    [=[30
7
12
2.5
8
0
1
0
0.52359877559829893
1.0471975511965979
0.78539816339744828
5
0.25
2.7182818284590451
2
1
3
9
-3.0000000000000004
0
1
0
0.88137358701954305
1.3169578969248166
0.54930614433405478
0.78539816339744828
2
3
-1
-3
-2
5
1.6094379124341003
-1
0
1
3.1415926535897931
2.7182818284590451
1.6180339887498949]=]
    NUMERIC_COMPARISON
)

# Math - Division edge cases

add_hurtip_success_test(
    math_division_by_zero
    tests/import/math/valid/edge_cases/math_division_by_zero_test.hurtip
    [=[5
inf
-inf
nan
-inf
inf
0
-0
nan
nan]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_inverse_zero
    tests/import/math/valid/edge_cases/math_inverse_zero_test.hurtip
    [=[0.5
inf
-inf
0
-0
nan]=]
    NUMERIC_COMPARISON
)

# Math validation - Invalid arguments

add_hurtip_error_test(
    math_sin_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_sin_invalid_arguments_test.hurtip
    "Native function 'sin' failed: Function 'sin' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_pow_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_pow_invalid_arguments_test.hurtip
    "Native function 'pow' failed: Function 'pow' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_sum_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_sum_invalid_arguments_test.hurtip
    "Native function 'sum' failed: Function 'sum' expects exactly 2 arguments"
)

add_hurtip_success_test(
    math_arithmetic_edge_cases
    tests/import/math/valid/edge_cases/math_arithmetic_edge_cases_test.hurtip
    [=[30
nan
nan
nan
inf
-inf
inf
-inf
nan
-0
0
inf
7
nan
nan
nan
inf
-inf
nan
nan
inf
-inf
-0
0
-inf
12
nan
nan
nan
nan
nan
nan
inf
-inf
inf
inf
-inf
-0
0
inf
-inf]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_mod_edge_cases
    tests/import/math/valid/edge_cases/math_mod_edge_cases_test.hurtip
    [=[1
-1
1
-1
1.5
-1.5
nan
nan
nan
nan
nan
nan
5
-5
5
-5
nan
nan
nan
nan
nan
0
-0
0
-0
0
-0]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_abs_edge_cases
    tests/import/math/valid/edge_cases/math_abs_edge_cases_test.hurtip
    [=[10
10
0.5
0.5
0
0
inf
inf
nan
1e308
1e308
1e-308
1e-308]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_roots_edge_cases
    tests/import/math/valid/edge_cases/math_roots_edge_cases_test.hurtip
    [=[0
-0
1
2
9
0.5
nan
nan
inf
nan
nan
1e154
1e-154
0
-0
1
-1
2
-2
3
-3
0.5
-0.5
inf
-inf
nan
1e100
-1e100
1e-100
-1e-100]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_exp_edge_cases
    tests/import/math/valid/edge_cases/math_exp_edge_cases_test.hurtip
    [=[1
1
2.718281828459045
0.3678794411714423
7.38905609893065
0.1353352832366127
inf
0
nan
8.218407461554972e307
inf
inf
9.85967654375977e-305
3.307553003638408e-308
1.216780750623423e-308
4.9406564584124654e-324
0
0]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_rounding_edge_cases
    tests/import/math/valid/edge_cases/math_rounding_edge_cases_test.hurtip
    [=[2
-3
0
-1
2
-2
0
-0
inf
-inf
nan
1e308
-1e308
3
-2
1
-0
2
-2
0
-0
inf
-inf
nan
1e308
-1e308
2
3
3
-2
-3
-3
0
-0
1
-1
0
-0
inf
-inf
nan
1e308
-1e308
2
-2
0
-0
2
-2
0
-0
inf
-inf
nan
1e308
-1e308]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_hypot_edge_cases
    tests/import/math/valid/edge_cases/math_hypot_edge_cases_test.hurtip
    [=[5
5
5
5
13
0
0
0
0
5
5
inf
inf
inf
inf
inf
inf
nan
nan
nan
inf
inf
inf
inf
1.4142135623730951e308
inf
1.414213562373095e-308
5e-200
5e200
1e308]=]
    NUMERIC_COMPARISON
)

# Math validation - Invalid types

add_hurtip_error_test(
    math_sin_invalid_type
    tests/import/math/validation/invalid_types/trigonometry/math_sin_invalid_type_test.hurtip
    "Native function 'sin' failed: Function 'sin' expects numeric argument"
)

add_hurtip_error_test(
    math_pow_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_pow_invalid_type_test.hurtip
    "Native function 'pow' failed: Function 'pow' expects numeric arguments"
)

add_hurtip_error_test(
    math_sum_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_sum_invalid_type_test.hurtip
    "Native function 'sum' failed: Function 'sum' expects numeric arguments"
)

# Native imports - String

add_hurtip_success_test(
    string_import
    tests/import/string_import_test.hurtip
    [=[3
5
Hu
H
6
true
true
pitruH
true
123]=]
)

add_hurtip_success_test(
    scientific_literals
    tests/import/scientific_literals.hurtip
    [=[10
0.01
1.0000000000000001e-250
3848192000000
1000
25000
0.00125]=]
)

add_hurtip_success_test(
    string_slice
    tests/import/string_slice_test.hurtip
    [=[
Hu
rt
Hurtip
]=]
)

add_hurtip_success_test(
    string_search
    tests/import/string_search_test.hurtip
    [=[
6
-1
0
6
-1
11]=]
)

add_hurtip_success_test(
    string_charat
    tests/import/string_charat_test.hurtip
    [=[
H
p
r]=]
)

add_hurtip_error_test(
    string_charat_negative
    tests/import/string_charat_negative_test.hurtip
    "Native function 'charAt' failed: Index must be a non-negative integer"
)

add_hurtip_error_test(
    string_charat_fractional
    tests/import/string_charat_fractional_test.hurtip
    "Native function 'charAt' failed: Index must be a non-negative integer"
)

add_hurtip_error_test(
    string_charat_out_of_range
    tests/import/string_charat_out_of_range_test.hurtip
    "Native function 'charAt' failed: Index exceeds string length"
)

add_hurtip_error_test(
    string_charat_invalid_type
    tests/import/string_charat_invalid_type_test.hurtip
    "Native function 'charAt' failed: Function 'charAt' expects a string and a numeric argument"
)

add_hurtip_error_test(
    string_charat_missing_argument
    tests/import/string_charat_missing_argument_test.hurtip
    "Native function 'charAt' failed: Function 'charAt' expects exactly 2 arguments"
)

add_hurtip_error_test(
    string_slice_negative
    tests/import/string_slice_negative_test.hurtip
    "Native function 'slice' failed: Index must be a non-negative integer"
)

add_hurtip_error_test(
    string_slice_fractional
    tests/import/string_slice_fractional_test.hurtip
    "Native function 'slice' failed: Index must be a non-negative integer"
)

add_hurtip_error_test(
    string_slice_invalid_range
    tests/import/string_slice_invalid_range_test.hurtip
    "Native function 'slice' failed: Function 'slice' expects start to be less than or equal to end"
)

add_hurtip_error_test(
    string_slice_out_of_range
    tests/import/string_slice_out_of_range_test.hurtip
    "Native function 'slice' failed: Function 'slice' indices must not exceed the string length"
)

add_hurtip_success_test(
    string_length
    tests/import/string_length_test.hurtip
    [=[
6
0
11]=]
)

add_hurtip_success_test(
    string_reverse
    tests/import/string_reverse_test.hurtip
    [=[
pitruH

A
oacamargorp]=]
)

add_hurtip_success_test(
    string_contains
    tests/import/string_contains_test.hurtip
    [=[
true
false
true
true
false
true]=]
)

add_hurtip_success_test(
    string_isnumeric
    tests/import/string_isnumeric_test.hurtip
    "true
true
false
false
false
true
false
false
false
false
true
true
true
true
false"
)

add_hurtip_success_test(
    string_tonumber
    tests/import/string_tonumber_test.hurtip
    "123
12.5
-42
42
-3.1400000000000001"
)

add_hurtip_success_test(
    string_tonumber_scientific
    tests/import/string_tonumber_scientific_test.hurtip
    "true
true
true
1000
3848192000000
1.0000000000000001e-250
-0.00025000000000000001"
)

add_hurtip_error_test(
    string_tonumber_hex
    tests/import/string_tonumber_hex_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

add_hurtip_error_test(
    string_tonumber_overflow
    tests/import/string_tonumber_overflow_test.hurtip
    "Numeric value out of range"
)

add_hurtip_error_test(
    string_tonumber_nan
    tests/import/string_tonumber_nan_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

add_hurtip_error_test(
    string_tonumber_inf
    tests/import/string_tonumber_inf_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

add_hurtip_error_test(
    string_tonumber_space
    tests/import/string_tonumber_space_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

add_hurtip_error_test(
    string_tonumber_trailing_space
    tests/import/string_tonumber_trailing_space_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

add_hurtip_error_test(
    string_tonumber_empty
    tests/import/string_tonumber_empty_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

add_hurtip_error_test(
    string_tonumber_invalid
    tests/import/string_tonumber_invalid_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
)

# Import errors

add_hurtip_error_test(
    unknown_import
    tests/import/errors/unknown_import_test.hurtip
    "Unknown native library: unknown"
)

add_hurtip_error_test(
    unknown_native_function
    tests/import/errors/unknown_function_test.hurtip
    "Unknown function 'subtract' in library 'math'"
)

# Generic native import validation

add_hurtip_error_test(
    invalid_native_arguments
    tests/import/validation/invalid_native_arguments_test.hurtip
    "Native function 'sum' failed: Function 'sum' expects exactly 2 arguments"
)

add_hurtip_error_test(
    invalid_native_types
    tests/import/validation/invalid_native_types_test.hurtip
    "Native function 'sum' failed: Function 'sum' expects numeric arguments"
)

# Parser - successful programs

add_hurtip_success_test(
    parser_function_braces
    tests/parser/blocks/function_braces_test.hurtip
    [=[30]=]
)

add_hurtip_success_test(
    parser_braces
    tests/parser/blocks/parser_braces_test.hurtip
    [=[20
10]=]
)

add_hurtip_success_test(
    parser_while_braces
    tests/parser/blocks/while_braces_test.hurtip
    [=[0
1
2
3]=]
)

# Parser - expected errors

add_hurtip_error_test(
    parser_duplicate_operator
    tests/parser/expressions/parser_duplicate_operator_test.hurtip
    "Expected an expression"
)

add_hurtip_error_test(
    parser_incomplete_expression
    tests/parser/expressions/parser_incomplete_expression_test.hurtip
    "Expected an expression"
)

add_hurtip_error_test(
    parser_invalid_argument
    tests/parser/calls/parser_invalid_argument_test.hurtip
    "Expected an expression"
)

add_hurtip_error_test(
    parser_invalid_block
    tests/parser/blocks/parser_invalid_block_test.hurtip
    "Expected '{' to begin block"
)

add_hurtip_error_test(
    parser_invalid_call
    tests/parser/calls/parser_invalid_call_test.hurtip
    "Expected ')' after function arguments"
)

add_hurtip_error_test(
    parser_missing_brace
    tests/parser/blocks/parser_missing_brace_test.hurtip
    "Expected '}' to close block"
)

add_hurtip_error_test(
    parser_missing_parenthesis
    tests/parser/calls/parser_missing_parenthesis_test.hurtip
    "Expected ')' after if condition"
)

add_hurtip_error_test(
    parser_trailing_comma
    tests/parser/calls/parser_trailing_comma_test.hurtip
    "Expected an expression"
)

# Scopes

add_hurtip_success_test(
    block_assignment
    tests/scopes/blocks/block_assignment_test.hurtip
    [=[50
50]=]
)

add_hurtip_success_test(
    block_scope
    tests/scopes/blocks/block_scope_test.hurtip
    [=[20
10]=]
)

add_hurtip_success_test(
    else_scope
    tests/scopes/conditionals/else_scope_test.hurtip
    [=[30
10]=]
)

add_hurtip_success_test(
    loop_control_scope
    tests/scopes/loops/loop_control_scope_test.hurtip
    [=[10
12
4]=]
)

add_hurtip_success_test(
    while_scope
    tests/scopes/loops/while_scope_test.hurtip
    [=[10
11
12
3]=]
)

# For loops

add_hurtip_success_test(
    basic_for
    tests/programs/for/basic_for.hurtip
    [=[1
2
3
3]=]
)

add_hurtip_success_test(
    nested_for
    tests/programs/for/nested_for.hurtip
    [=[27]=]
)

add_hurtip_success_test(
    break_for
    tests/programs/for/break_for.hurtip
    [=[1
2]=]
)

add_hurtip_success_test(
    continue_for
    tests/programs/for/continue_for.hurtip
    [=[12]=]
)

add_hurtip_success_test(
    break_continue_for
    tests/programs/for/break_continue_for.hurtip
    [=[18]=]
)

# Arrays

add_hurtip_success_test(
    array_creation
    tests/arrays/creation/array_creation_test.hurtip
    [=[[10, 20, 30]
[Ana, João, Maria]
[]]=]
)

add_hurtip_success_test(
    array_mixed
    tests/arrays/composition/array_mixed_test.hurtip
    [=[[10, Hurtip, true, false]
10
Hurtip
true
false]=]
)

add_hurtip_success_test(
    array_nested
    tests/arrays/composition/array_nested_test.hurtip
    [=[[[1, 2], [3, 4]]
[1, 2]
[3, 4]
1
4]=]
)

add_hurtip_success_test(
    array_assignment
    tests/arrays/assignment/array_assignment_test.hurtip
    [=[[100, 20, 30]
[[1, 99], [3, 4]]]=]
)

add_hurtip_success_test(
    array_length
    tests/arrays/properties/array_length_test.hurtip
    [=[3
0
2
2]=]
)

add_hurtip_error_test(
    array_negative_index
    tests/arrays/indexing/array_negative_index_test.hurtip
    "Array index must be a non-negative integer"
)

add_hurtip_error_test(
    array_fractional_index
    tests/arrays/indexing/array_fractional_index_test.hurtip
    "Array index must be a non-negative integer"
)

add_hurtip_error_test(
    array_out_of_range
    tests/arrays/bounds/array_out_of_range_test.hurtip
    "Array index out of range"
)

add_hurtip_error_test(
    array_invalid_object
    tests/arrays/errors/array_invalid_object_test.hurtip
    "Index access requires an array"
)

# Dynamic array expansion

add_hurtip_success_test(
    array_dynamic_expansion
    tests/arrays/assignment/dynamic_array_expansion.hurtip
    [=[[1, 2, 3]]=]
)

add_hurtip_success_test(
    array_dynamic_expansion_gap
    tests/arrays/assignment/dynamic_array_expansion_gap.hurtip
    [=[[1, 2, 0, 0, 0, 10]]=]
)

add_hurtip_error_test(
    array_out_of_bounds_read
    tests/arrays/bounds/array_out_of_bounds_read.hurtip
    "Array index out of range"
)

# Lexer unit tests

add_executable(lexer_tests
    lexer/lexer_test.cpp
    ${PROJECT_SOURCE_DIR}/src/lexer/lexer.cpp
)

target_include_directories(lexer_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(lexer_tests PRIVATE /W4)
else()
    target_compile_options(lexer_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME lexer_unit_tests
    COMMAND lexer_tests
)

# Parser unit tests

add_executable(parser_tests
    parser/parser_test.cpp
    ${PROJECT_SOURCE_DIR}/src/lexer/lexer.cpp
    ${PROJECT_SOURCE_DIR}/src/parser/parser.cpp
)

target_include_directories(parser_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(parser_tests PRIVATE /W4)
else()
    target_compile_options(parser_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME parser_unit_tests
    COMMAND parser_tests
)

# Interpreter module recovery tests

add_executable(interpreter_module_recovery_tests
    modules/interpreter_module_recovery_test.cpp
    ${PROJECT_SOURCE_DIR}/src/numeric/numeric.cpp
    ${PROJECT_SOURCE_DIR}/src/lexer/lexer.cpp
    ${PROJECT_SOURCE_DIR}/src/parser/parser.cpp
    ${PROJECT_SOURCE_DIR}/src/interpreter/interpreter.cpp
    ${PROJECT_SOURCE_DIR}/src/interpreter/interpreter_expressions.cpp
    ${PROJECT_SOURCE_DIR}/src/environment/environment.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/native_registry.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/module_manager.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/math.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/string.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/standard_library.cpp
)

target_include_directories(interpreter_module_recovery_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_definitions(interpreter_module_recovery_tests
    PRIVATE
        HURTIP_PROJECT_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)

if(MSVC)
    target_compile_options(interpreter_module_recovery_tests PRIVATE /W4)
else()
    target_compile_options(interpreter_module_recovery_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME interpreter_module_recovery
    COMMAND interpreter_module_recovery_tests
)


# Interpreter module isolation tests

add_executable(interpreter_module_isolation_tests
    modules/interpreter_module_isolation_test.cpp
    ${PROJECT_SOURCE_DIR}/src/numeric/numeric.cpp
    ${PROJECT_SOURCE_DIR}/src/lexer/lexer.cpp
    ${PROJECT_SOURCE_DIR}/src/parser/parser.cpp
    ${PROJECT_SOURCE_DIR}/src/interpreter/interpreter.cpp
    ${PROJECT_SOURCE_DIR}/src/interpreter/interpreter_expressions.cpp
    ${PROJECT_SOURCE_DIR}/src/environment/environment.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/native_registry.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/module_manager.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/math.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/string.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/standard_library.cpp
)

target_include_directories(interpreter_module_isolation_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_definitions(interpreter_module_isolation_tests
    PRIVATE
        HURTIP_PROJECT_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)

if(MSVC)
    target_compile_options(interpreter_module_isolation_tests PRIVATE /W4)
else()
    target_compile_options(interpreter_module_isolation_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME interpreter_module_isolation
    COMMAND interpreter_module_isolation_tests
)


# Math argument validation batch

add_hurtip_error_test(
    math_sub_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_sub_invalid_arguments_test.hurtip
    "Native function 'sub' failed: Function 'sub' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_sub_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_sub_invalid_type_test.hurtip
    "Native function 'sub' failed: Function 'sub' expects numeric arguments"
)

add_hurtip_error_test(
    math_mul_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_mul_invalid_arguments_test.hurtip
    "Native function 'mul' failed: Function 'mul' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_mul_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_mul_invalid_type_test.hurtip
    "Native function 'mul' failed: Function 'mul' expects numeric arguments"
)

add_hurtip_error_test(
    math_div_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_div_invalid_arguments_test.hurtip
    "Native function 'div' failed: Function 'div' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_div_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_div_invalid_type_test.hurtip
    "Native function 'div' failed: Function 'div' expects numeric arguments"
)

add_hurtip_error_test(
    math_cos_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_cos_invalid_arguments_test.hurtip
    "Native function 'cos' failed: Function 'cos' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_cos_invalid_type
    tests/import/math/validation/invalid_types/trigonometry/math_cos_invalid_type_test.hurtip
    "Native function 'cos' failed: Function 'cos' expects numeric argument"
)

add_hurtip_error_test(
    math_tan_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_tan_invalid_arguments_test.hurtip
    "Native function 'tan' failed: Function 'tan' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_tan_invalid_type
    tests/import/math/validation/invalid_types/trigonometry/math_tan_invalid_type_test.hurtip
    "Native function 'tan' failed: Function 'tan' expects numeric argument"
)

add_hurtip_error_test(
    math_asin_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_asin_invalid_arguments_test.hurtip
    "Native function 'asin' failed: Function 'asin' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_asin_invalid_type
    tests/import/math/validation/invalid_types/trigonometry/math_asin_invalid_type_test.hurtip
    "Native function 'asin' failed: Function 'asin' expects numeric argument"
)

add_hurtip_error_test(
    math_acos_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_acos_invalid_arguments_test.hurtip
    "Native function 'acos' failed: Function 'acos' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_acos_invalid_type
    tests/import/math/validation/invalid_types/trigonometry/math_acos_invalid_type_test.hurtip
    "Native function 'acos' failed: Function 'acos' expects numeric argument"
)

add_hurtip_error_test(
    math_atan_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_atan_invalid_arguments_test.hurtip
    "Native function 'atan' failed: Function 'atan' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_atan_invalid_type
    tests/import/math/validation/invalid_types/trigonometry/math_atan_invalid_type_test.hurtip
    "Native function 'atan' failed: Function 'atan' expects numeric argument"
)

add_hurtip_error_test(
    math_abs_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_abs_invalid_arguments_test.hurtip
    "Native function 'abs' failed: Function 'abs' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_abs_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_abs_invalid_type_test.hurtip
    "Native function 'abs' failed: Function 'abs' expects numeric argument"
)

add_hurtip_error_test(
    math_inv_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_inv_invalid_arguments_test.hurtip
    "Native function 'inv' failed: Function 'inv' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_inv_invalid_type
    tests/import/math/validation/invalid_types/arithmetic/math_inv_invalid_type_test.hurtip
    "Native function 'inv' failed: Function 'inv' expects numeric argument"
)

add_hurtip_error_test(
    math_exp_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_exp_invalid_arguments_test.hurtip
    "Native function 'exp' failed: Function 'exp' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_exp_invalid_type
    tests/import/math/validation/invalid_types/logarithms/math_exp_invalid_type_test.hurtip
    "Native function 'exp' failed: Function 'exp' expects numeric argument"
)

add_hurtip_error_test(
    math_log10_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_log10_invalid_arguments_test.hurtip
    "Native function 'log10' failed: Function 'log10' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_log10_invalid_type
    tests/import/math/validation/invalid_types/logarithms/math_log10_invalid_type_test.hurtip
    "Native function 'log10' failed: Function 'log10' expects numeric argument"
)

add_hurtip_error_test(
    math_log_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_log_invalid_arguments_test.hurtip
    "Native function 'log' failed: Function 'log' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_log_invalid_type
    tests/import/math/validation/invalid_types/logarithms/math_log_invalid_type_test.hurtip
    "Native function 'log' failed: Function 'log' expects numeric argument"
)

add_hurtip_error_test(
    math_log2_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_log2_invalid_arguments_test.hurtip
    "Native function 'log2' failed: Function 'log2' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_log2_invalid_type
    tests/import/math/validation/invalid_types/logarithms/math_log2_invalid_type_test.hurtip
    "Native function 'log2' failed: Function 'log2' expects numeric argument"
)

add_hurtip_error_test(
    math_sqrt_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_sqrt_invalid_arguments_test.hurtip
    "Native function 'sqrt' failed: Function 'sqrt' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_sqrt_invalid_type
    tests/import/math/validation/invalid_types/roots/math_sqrt_invalid_type_test.hurtip
    "Native function 'sqrt' failed: Function 'sqrt' expects numeric argument"
)

add_hurtip_error_test(
    math_cbrt_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_cbrt_invalid_arguments_test.hurtip
    "Native function 'cbrt' failed: Function 'cbrt' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_cbrt_invalid_type
    tests/import/math/validation/invalid_types/roots/math_cbrt_invalid_type_test.hurtip
    "Native function 'cbrt' failed: Function 'cbrt' expects numeric argument"
)

add_hurtip_error_test(
    math_sinh_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_sinh_invalid_arguments_test.hurtip
    "Native function 'sinh' failed: Function 'sinh' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_sinh_invalid_type
    tests/import/math/validation/invalid_types/hyperbolic/math_sinh_invalid_type_test.hurtip
    "Native function 'sinh' failed: Function 'sinh' expects numeric argument"
)

add_hurtip_error_test(
    math_cosh_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_cosh_invalid_arguments_test.hurtip
    "Native function 'cosh' failed: Function 'cosh' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_cosh_invalid_type
    tests/import/math/validation/invalid_types/hyperbolic/math_cosh_invalid_type_test.hurtip
    "Native function 'cosh' failed: Function 'cosh' expects numeric argument"
)

add_hurtip_error_test(
    math_tanh_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_tanh_invalid_arguments_test.hurtip
    "Native function 'tanh' failed: Function 'tanh' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_tanh_invalid_type
    tests/import/math/validation/invalid_types/hyperbolic/math_tanh_invalid_type_test.hurtip
    "Native function 'tanh' failed: Function 'tanh' expects numeric argument"
)

# Math validation - Valid domain boundaries

add_hurtip_success_test(
    math_pow_edge_cases
    tests/import/math/valid/edge_cases/math_pow_edge_cases_test.hurtip
    [=[1
1
0
1
-8
4
nan
1
1
0.125
inf
inf
0
0
inf
nan
nan
-0
0
-inf
inf]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_sqrt_zero
    tests/import/math/valid/roots/math_sqrt_zero_test.hurtip
    [=[0]=]
)

add_hurtip_success_test(
    math_log_one
    tests/import/math/valid/logarithms/math_log_one_test.hurtip
    [=[0]=]
)

add_hurtip_success_test(
    math_log10_one
    tests/import/math/valid/logarithms/math_log10_one_test.hurtip
    [=[0]=]
)

add_hurtip_success_test(
    math_log2_one
    tests/import/math/valid/logarithms/math_log2_one_test.hurtip
    [=[0]=]
)

add_hurtip_success_test(
    math_logarithms_edge_cases
    tests/import/math/valid/edge_cases/math_logarithms_edge_cases_test.hurtip
    [=[-inf
-inf
nan
inf
nan
nan
1
-inf
-inf
nan
inf
nan
nan
3
-inf
-inf
nan
inf
nan
nan
2]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_logHypot_edge_cases
    tests/import/math/valid/edge_cases/math_logHypot_edge_cases_test.hurtip
    [=[-inf
-inf
0
0
1.6094379124341003
1.6094379124341003
inf
inf
inf
nan
nan
nan
inf
inf
709.54278223244603
710.07341048350816
-708.84963505188614
-736.48066730069399
-744.09349833110127
709.19620864216608
709.19620864216608
5e-17
5e-21
2.2204460492503128e-16
-1.1102230246251565e-16
1.6094379124341003
1.6094379124341003
1.6094379124341003
1.6094379124341003]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_asin_one
    tests/import/math/valid/trigonometry/math_asin_one_test.hurtip
    [=[1.5707963267948966]=]
)

add_hurtip_success_test(
    math_asin_minus_one
    tests/import/math/valid/trigonometry/math_asin_minus_one_test.hurtip
    [=[-1.5707963267948966]=]
)

add_hurtip_success_test(
    math_acos_one
    tests/import/math/valid/trigonometry/math_acos_one_test.hurtip
    [=[0]=]
)

add_hurtip_success_test(
    math_acos_minus_one
    tests/import/math/valid/trigonometry/math_acos_minus_one_test.hurtip
    [=[3.1415926535897931]=]
)

add_hurtip_success_test(
    math_trigonometry_edge_cases
    tests/import/math/valid/edge_cases/math_trigonometry_edge_cases_test.hurtip
    [=[0
-0
nan
nan
nan
0.8414709848078965
1
1
nan
nan
nan
0.5403023058681398
0
-0
nan
nan
nan
1.5574077246549023]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_inverse_trigonometry_edge_cases
    tests/import/math/valid/edge_cases/math_inverse_trigonometry_edge_cases_test.hurtip
    [=[0
-0
nan
nan
nan
nan
nan
1.5707963267948966
1.5707963267948966
nan
nan
nan
nan
nan
0
-0
1.5707963267948966
-1.5707963267948966
nan
0.7853981633974483
-0.7853981633974483
1.1071487177940904]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_atan2_edge_cases
    tests/import/math/valid/edge_cases/math_atan2_edge_cases_test.hurtip
    [=[0
-0
3.141592653589793
-3.141592653589793
0.7853981633974483
2.356194490192345
-2.356194490192345
-0.7853981633974483
1.5707963267948966
-1.5707963267948966
0
-0
3.141592653589793
-3.141592653589793
0.7853981633974483
2.356194490192345
-0.7853981633974483
-2.356194490192345
nan
nan]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_acosh_one
    tests/import/math/valid/hyperbolic/math_acosh_one_test.hurtip
    [=[0]=]
)

add_hurtip_success_test(
    math_atanh_below_one
    tests/import/math/valid/hyperbolic/math_atanh_below_one_test.hurtip
    [=[3.8002011672501994]=]
)

add_hurtip_success_test(
    math_atanh_minus_below_one
    tests/import/math/valid/hyperbolic/math_atanh_minus_below_one_test.hurtip
    [=[-3.8002011672501994]=]
)

add_hurtip_success_test(
    math_hyperbolic_edge_cases
    tests/import/math/valid/edge_cases/math_hyperbolic_edge_cases_test.hurtip
    [=[0
-0
inf
-inf
nan
1.1752011936438014
-1.1752011936438014
inf
-inf
1
1
inf
inf
nan
1.5430806348152437
1.5430806348152437
inf
inf
0
-0
1
-1
nan
0.7615941559557649
-0.7615941559557649
1
-1]=]
    NUMERIC_COMPARISON
)

add_hurtip_success_test(
    math_inverse_hyperbolic_edge_cases
    tests/import/math/valid/edge_cases/math_inverse_hyperbolic_edge_cases_test.hurtip
    [=[0
-0
inf
-inf
nan
0.881373587019543
-0.881373587019543
nan
nan
nan
nan
0
1.3169578969248166
inf
nan
nan
0
-0
0.5493061443340548
-0.5493061443340548
inf
-inf
nan
nan
nan
nan
nan]=]
    NUMERIC_COMPARISON
)

# Math validation - Remaining argument validation

add_hurtip_error_test(
    math_asinh_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_asinh_invalid_arguments_test.hurtip
    "Native function 'asinh' failed: Function 'asinh' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_asinh_invalid_types
    tests/import/math/validation/invalid_types/hyperbolic/math_asinh_invalid_type_test.hurtip
    "Native function 'asinh' failed: Function 'asinh' expects numeric argument"
)

add_hurtip_error_test(
    math_acosh_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_acosh_invalid_arguments_test.hurtip
    "Native function 'acosh' failed: Function 'acosh' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_acosh_invalid_types
    tests/import/math/validation/invalid_types/hyperbolic/math_acosh_invalid_type_test.hurtip
    "Native function 'acosh' failed: Function 'acosh' expects numeric argument"
)

add_hurtip_error_test(
    math_atanh_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_atanh_invalid_arguments_test.hurtip
    "Native function 'atanh' failed: Function 'atanh' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_atanh_invalid_types
    tests/import/math/validation/invalid_types/hyperbolic/math_atanh_invalid_type_test.hurtip
    "Native function 'atanh' failed: Function 'atanh' expects numeric argument"
)

add_hurtip_error_test(
    math_atan2_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_atan2_invalid_arguments_test.hurtip
    "Native function 'atan2' failed: Function 'atan2' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_atan2_invalid_types
    tests/import/math/validation/invalid_types/trigonometry/math_atan2_invalid_type_test.hurtip
    "Native function 'atan2' failed: Function 'atan2' expects numeric arguments"
)

add_hurtip_error_test(
    math_floor_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_floor_invalid_arguments_test.hurtip
    "Native function 'floor' failed: Function 'floor' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_floor_invalid_types
    tests/import/math/validation/invalid_types/rounding/math_floor_invalid_type_test.hurtip
    "Native function 'floor' failed: Function 'floor' expects numeric argument"
)

add_hurtip_error_test(
    math_ceil_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_ceil_invalid_arguments_test.hurtip
    "Native function 'ceil' failed: Function 'ceil' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_ceil_invalid_types
    tests/import/math/validation/invalid_types/rounding/math_ceil_invalid_type_test.hurtip
    "Native function 'ceil' failed: Function 'ceil' expects numeric argument"
)

add_hurtip_error_test(
    math_mod_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_mod_invalid_arguments_test.hurtip
    "Native function 'mod' failed: Function 'mod' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_mod_invalid_types
    tests/import/math/validation/invalid_types/arithmetic/math_mod_invalid_type_test.hurtip
    "Native function 'mod' failed: Function 'mod' expects numeric arguments"
)

add_hurtip_error_test(
    math_round_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_round_invalid_arguments_test.hurtip
    "Native function 'round' failed: Function 'round' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_round_invalid_types
    tests/import/math/validation/invalid_types/rounding/math_round_invalid_type_test.hurtip
    "Native function 'round' failed: Function 'round' expects numeric argument"
)

add_hurtip_error_test(
    math_trunc_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_trunc_invalid_arguments_test.hurtip
    "Native function 'trunc' failed: Function 'trunc' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_trunc_invalid_types
    tests/import/math/validation/invalid_types/rounding/math_trunc_invalid_type_test.hurtip
    "Native function 'trunc' failed: Function 'trunc' expects numeric argument"
)

add_hurtip_error_test(
    math_hypot_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_hypot_invalid_arguments_test.hurtip
    "Native function 'hypot' failed: Function 'hypot' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_hypot_invalid_types
    tests/import/math/validation/invalid_types/roots/math_hypot_invalid_type_test.hurtip
    "Native function 'hypot' failed: Function 'hypot' expects numeric arguments"
)

add_hurtip_error_test(
    math_logHypot_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_logHypot_invalid_arguments_test.hurtip
    "Native function 'logHypot' failed: Function 'logHypot' expects exactly 2 arguments"
)

add_hurtip_error_test(
    math_logHypot_invalid_types
    tests/import/math/validation/invalid_types/logarithms/math_logHypot_invalid_type_test.hurtip
    "Native function 'logHypot' failed: Function 'logHypot' expects numeric arguments"
)

add_hurtip_error_test(
    math_sign_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_sign_invalid_arguments_test.hurtip
    "Native function 'sign' failed: Function 'sign' expects exactly 1 argument"
)

add_hurtip_error_test(
    math_sign_invalid_types
    tests/import/math/validation/invalid_types/other/math_sign_invalid_type_test.hurtip
    "Native function 'sign' failed: Function 'sign' expects numeric argument"
)

add_hurtip_success_test(
    math_sign_edge_cases
    tests/import/math/valid/edge_cases/math_sign_edge_cases_test.hurtip
    [=[1
-1
1
-1
0
-0
1
-1
nan]=]
    NUMERIC_COMPARISON
)

add_hurtip_error_test(
    math_PI_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_PI_invalid_arguments_test.hurtip
    "PI takes no arguments"
)

add_hurtip_error_test(
    math_E_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_E_invalid_arguments_test.hurtip
    "E takes no arguments"
)

add_hurtip_error_test(
    math_PHI_invalid_arguments
    tests/import/math/validation/invalid_arguments/math_PHI_invalid_arguments_test.hurtip
    "PHI takes no arguments"
)

# Native registry unit tests

add_executable(native_registry_tests
    modules/native_registry_test.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/native_registry.cpp
)

target_include_directories(native_registry_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(native_registry_tests PRIVATE /W4)
else()
    target_compile_options(native_registry_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME native_registry_unit_tests
    COMMAND native_registry_tests
)


# Standard library unit tests

add_executable(standard_library_tests
    modules/standard_library_test.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/native_registry.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/math.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/string.cpp
    ${PROJECT_SOURCE_DIR}/src/libraries/standard_library.cpp
    ${PROJECT_SOURCE_DIR}/src/numeric/numeric.cpp
)

target_include_directories(standard_library_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(standard_library_tests PRIVATE /W4)
else()
    target_compile_options(standard_library_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME standard_library_unit_tests
    COMMAND standard_library_tests
)

# Module manager unit tests

add_executable(module_manager_tests
    modules/module_manager_test.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/native_registry.cpp
    ${PROJECT_SOURCE_DIR}/src/modules/module_manager.cpp
    ${PROJECT_SOURCE_DIR}/src/environment/environment.cpp
)

target_include_directories(module_manager_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(module_manager_tests PRIVATE /W4)
else()
    target_compile_options(module_manager_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(
    NAME module_manager_unit_tests
    COMMAND module_manager_tests
)

# Module namespace integration tests

add_hurtip_error_test(
    module_no_functions_alias_conflict
    tests/modules/modules/namespaces/no_functions_alias_conflict_test.hurtip
    "Namespace already declared: first"
)

add_hurtip_success_test(
    module_no_functions_repeated_load
    tests/modules/modules/namespaces/no_functions_repeated_load_test.hurtip
    [=[First
Success]=]
)

add_hurtip_success_test(
    module_no_functions_multiple_aliases
    tests/modules/modules/namespaces/no_functions_multiple_aliases_test.hurtip
    [=[First
Success]=]
)

add_hurtip_error_test(
    module_conflict_with_native_alias
    tests/modules/modules/namespaces/module_native_conflict_test.hurtip
    "Namespace already imported: shared"
)

add_hurtip_error_test(
    native_alias_conflict_with_module
    tests/modules/modules/namespaces/native_module_conflict_test.hurtip
    "Namespace already declared: shared"
)

# Console I/O

add_hurtip_success_test(
    console_write_basic
    tests/console/write_basic_test.hurtip
    [=[Hurtip]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_values
    tests/console/write_values_test.hurtip
    [=[Hurtip 42 true false [1, 2, 3]]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_arguments
    tests/console/write_arguments_test.hurtip
    [=[A B 30]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_return
    tests/console/write_return_test.hurtip
    [=[Test[  ]]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_loop
    tests/console/write_loop_test.hurtip
    [=[*****]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_empty
    tests/console/write_empty_test.hurtip
    [=[]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_view
    tests/console/write_view_test.hurtip
    [=[Hurtip Language!
Console I/O
]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    console_write_whitespace
    tests/console/write_whitespace_test.hurtip
    [=[  Hurtip  ]=]
    EXACT_OUTPUT
)

# Console Input

add_hurtip_success_test(
    console_read_basic
    tests/console/read_basic_test.hurtip
    [=[Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/basic.txt
)

add_hurtip_success_test(
    console_read_prompt
    tests/console/read_prompt_test.hurtip
    [=[Name: Hello, Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/basic.txt
)

add_hurtip_success_test(
    console_read_whitespace
    tests/console/read_whitespace_test.hurtip
    [=[[  Hurtip  ]
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/whitespace.txt
)

add_hurtip_success_test(
    console_read_empty
    tests/console/read_empty_test.hurtip
    [=[[]
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/empty_line.txt
)

add_hurtip_success_test(
    console_read_multiple
    tests/console/read_multiple_test.hurtip
    [=[Name: Age: Hurtip 25
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/multiple.txt
)

add_hurtip_success_test(
    console_read_types
    tests/console/read_types_test.hurtip
    [=[[1, true, Test]OK
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/ok.txt
)

add_hurtip_success_test(
    console_read_expression
    tests/console/read_expression_test.hurtip
    [=[30OK
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/ok.txt
)

add_hurtip_success_test(
    console_read_string_return
    tests/console/read_string_return_test.hurtip
    [=[true
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/number.txt
)

add_hurtip_success_test(
    console_read_combined
    tests/console/read_combined_test.hurtip
    [=[Name: Hello, Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/basic.txt
)

add_hurtip_success_test(
    console_read_evaluation_once
    tests/console/read_evaluation_once_test.hurtip
    [=[Evaluated: Name: Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/basic.txt
)

add_hurtip_success_test(
    console_read_inside_function
    tests/console/read_inside_function_test.hurtip
    [=[Name: Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/basic.txt
)

add_hurtip_success_test(
    console_read_without_newline
    tests/console/read_basic_test.hurtip
    [=[Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/without_newline.txt
)

add_hurtip_success_test(
    console_read_shadowing
    tests/console/read_shadowing_test.hurtip
    [=[Custom: Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/eof.txt
)

add_hurtip_success_test(
    console_read_module_shadowing
    tests/console/read_module_shadowing_test.hurtip
    [=[Module: Hurtip
]=]
    EXACT_OUTPUT
    INPUT_FILE tests/console/inputs/eof.txt
)

add_hurtip_error_test(
    console_read_invalid_arguments
    tests/console/read_invalid_arguments_test.hurtip
    "Function 'read' expects 0 or 1 argument(s), but received 2"
    INPUT_FILE tests/console/inputs/eof.txt
)

add_hurtip_error_test(
    console_read_eof
    tests/console/read_eof_test.hurtip
    "Function 'read' failed to read input"
    INPUT_FILE tests/console/inputs/eof.txt
)

add_hurtip_error_test(
    console_read_shadowing_invalid
    tests/console/read_shadowing_invalid_test.hurtip
    "Function 'read' expects 1 argument(s), but received 0"
    INPUT_FILE tests/console/inputs/eof.txt
)

# Console Flush

add_test(
    NAME console_write_flush
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/console_flush_test.py"
        "$<TARGET_FILE:hurtip>"
        "${CMAKE_CURRENT_SOURCE_DIR}/console/write_flush_test.hurtip"
        write
)

add_test(
    NAME console_read_flush
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/console_flush_test.py"
        "$<TARGET_FILE:hurtip>"
        "${CMAKE_CURRENT_SOURCE_DIR}/console/read_prompt_test.hurtip"
        read
)

set_tests_properties(
    console_write_flush
    console_read_flush
    PROPERTIES TIMEOUT 30
)

# Function Shadowing

add_hurtip_success_test(
    shadowing_write
    tests/functions/shadowing/write_test.hurtip
    [=[Custom: Hurtip]=]
)

add_hurtip_success_test(
    shadowing_view
    tests/functions/shadowing/view_test.hurtip
    [=[Custom: Hurtip]=]
    EXACT_OUTPUT
)

add_hurtip_success_test(
    shadowing_namespace
    tests/functions/shadowing/namespace_test.hurtip
    [=[Module: Hurtip
Global: Hurtip]=]
)

add_hurtip_success_test(
    shadowing_global_fallback
    tests/functions/shadowing/global_fallback_test.hurtip
    [=[Global: Hurtip]=]
)

add_hurtip_success_test(
    shadowing_qualified
    tests/functions/shadowing/qualified_test.hurtip
    [=[Module: Hurtip
Global: Hurtip
4]=]
)

add_hurtip_success_test(
    shadowing_recursion
    tests/functions/shadowing/recursion_test.hurtip
    [=[120]=]
)

add_hurtip_success_test(
    shadowing_declaration_order
    tests/functions/shadowing/declaration_order_test.hurtip
    [=[Built-in
Custom: Hurtip]=]
)

add_hurtip_error_test(
    shadowing_invalid_arguments
    tests/functions/shadowing/invalid_arguments_test.hurtip
    "Function 'write' expects 1 argument(s), but received 0"
)

add_hurtip_error_test(
    shadowing_duplicate
    tests/functions/shadowing/duplicate_test.hurtip
    "Function already declared: write"
)

add_hurtip_error_test(
    shadowing_unknown_function
    tests/functions/shadowing/unknown_function_test.hurtip
    "Unknown function: unknownFunction"
)
