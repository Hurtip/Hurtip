
# Testes automatizados da Hurtip

set(HURTIP_TEST_RUNNER
    "${CMAKE_CURRENT_SOURCE_DIR}/run_test.cmake"
)

function(add_hurtip_success_test test_name source_file expected_output)
    add_test(
        NAME ${test_name}
        COMMAND
            ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:hurtip>"
            "-DSOURCE=${PROJECT_SOURCE_DIR}/${source_file}"
            "-DEXPECTED_OUTPUT=${expected_output}"
            "-DEXPECTED_ERROR="
            -P "${HURTIP_TEST_RUNNER}"
    )
endfunction()

function(add_hurtip_error_test test_name source_file expected_error)
    add_test(
        NAME ${test_name}
        COMMAND
            ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:hurtip>"
            "-DSOURCE=${PROJECT_SOURCE_DIR}/${source_file}"
            "-DEXPECTED_OUTPUT="
            "-DEXPECTED_ERROR=${expected_error}"
            -P "${HURTIP_TEST_RUNNER}"
    )
endfunction()

# Environment

add_hurtip_success_test(
    environment
    tests/environment/environment_test.hurtip
    [=[20
10
30]=]
)

# Functions

add_hurtip_success_test(
    nested_functions
    tests/functions/nested_functions_test.hurtip
    [=[30
30
10]=]
)

add_hurtip_success_test(
    recursion
    tests/functions/recursion_test.hurtip
    [=[120]=]
)

add_hurtip_success_test(
    recursion_scope
    tests/functions/recursion_scope_test.hurtip
    [=[15]=]
)

# Modules

add_hurtip_success_test(
    module_system
    tests/modules/module_test.hurtip
    [=[30
60]=]
)

# Native imports

add_hurtip_success_test(
    math_import
    tests/import/math_import_test.hurtip
    [=[30]=]
)

add_hurtip_success_test(
    math_alias
    tests/import/math_alias_test.hurtip
    [=[30]=]
)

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
false
false
false"
)

add_hurtip_success_test(
    string_tonumber
    tests/import/string_tonumber_test.hurtip
    "123
12.5
-42
42
-3.14"
)

add_hurtip_error_test(
    string_tonumber_scientific
    tests/import/string_tonumber_scientific_test.hurtip
    "Native function 'toNumber' failed: Invalid numeric string"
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


add_hurtip_error_test(
    unknown_import
    tests/import/unknown_import_test.hurtip
    "Unknown native library: unknown"
)

add_hurtip_error_test(
    unknown_native_function
    tests/import/unknown_function_test.hurtip
    "Unknown function 'subtract' in library 'math'"
)

add_hurtip_error_test(
    invalid_native_arguments
    tests/import/invalid_native_arguments_test.hurtip
    "Native function 'sum' failed: Function 'sum' expects exactly 2 arguments"
)

add_hurtip_error_test(
    invalid_native_types
    tests/import/invalid_native_types_test.hurtip
    "Native function 'sum' failed: Function 'sum' expects numeric arguments"
)

# Parser - successful programs

add_hurtip_success_test(
    parser_function_braces
    tests/parser/function_braces_test.hurtip
    [=[30]=]
)

add_hurtip_success_test(
    parser_braces
    tests/parser/parser_braces_test.hurtip
    [=[20
10]=]
)

add_hurtip_success_test(
    parser_while_braces
    tests/parser/while_braces_test.hurtip
    [=[0
1
2
3]=]
)

# Parser - expected errors

add_hurtip_error_test(
    parser_duplicate_operator
    tests/parser/parser_duplicate_operator_test.hurtip
    "Expected an expression"
)

add_hurtip_error_test(
    parser_incomplete_expression
    tests/parser/parser_incomplete_expression_test.hurtip
    "Expected an expression"
)

add_hurtip_error_test(
    parser_invalid_argument
    tests/parser/parser_invalid_argument_test.hurtip
    "Expected an expression"
)

add_hurtip_error_test(
    parser_invalid_block
    tests/parser/parser_invalid_block_test.hurtip
    "Expected '{' to begin block"
)

add_hurtip_error_test(
    parser_invalid_call
    tests/parser/parser_invalid_call_test.hurtip
    "Expected ')' after function arguments"
)

add_hurtip_error_test(
    parser_missing_brace
    tests/parser/parser_missing_brace_test.hurtip
    "Expected '}' to close block"
)

add_hurtip_error_test(
    parser_missing_parenthesis
    tests/parser/parser_missing_parenthesis_test.hurtip
    "Expected ')' after if condition"
)

add_hurtip_error_test(
    parser_trailing_comma
    tests/parser/parser_trailing_comma_test.hurtip
    "Expected an expression"
)

# Scopes

add_hurtip_success_test(
    block_assignment
    tests/scopes/block_assignment_test.hurtip
    [=[50
50]=]
)

add_hurtip_success_test(
    block_scope
    tests/scopes/block_scope_test.hurtip
    [=[20
10]=]
)

add_hurtip_success_test(
    else_scope
    tests/scopes/else_scope_test.hurtip
    [=[30
10]=]
)

add_hurtip_success_test(
    loop_control_scope
    tests/scopes/loop_control_scope_test.hurtip
    [=[10
12
4]=]
)

add_hurtip_success_test(
    while_scope
    tests/scopes/while_scope_test.hurtip
    [=[10
11
12
3]=]
)


# Arrays

add_hurtip_success_test(
    array_creation
    tests/arrays/array_creation_test.hurtip
    [=[[10, 20, 30]
[Ana, João, Maria]
[]]=]
)

add_hurtip_success_test(
    array_mixed
    tests/arrays/array_mixed_test.hurtip
    [=[[10, Hurtip, true, false]
10
Hurtip
true
false]=]
)

add_hurtip_success_test(
    array_nested
    tests/arrays/array_nested_test.hurtip
    [=[[[1, 2], [3, 4]]
[1, 2]
[3, 4]
1
4]=]
)

add_hurtip_success_test(
    array_assignment
    tests/arrays/array_assignment_test.hurtip
    [=[[100, 20, 30]
[[1, 99], [3, 4]]]=]
)

add_hurtip_success_test(
    array_length
    tests/arrays/array_length_test.hurtip
    [=[3
0
2
2]=]
)

add_hurtip_error_test(
    array_negative_index
    tests/arrays/array_negative_index_test.hurtip
    "Array index must be a non-negative integer"
)

add_hurtip_error_test(
    array_fractional_index
    tests/arrays/array_fractional_index_test.hurtip
    "Array index must be a non-negative integer"
)

add_hurtip_error_test(
    array_out_of_range
    tests/arrays/array_out_of_range_test.hurtip
    "Array index out of range"
)

add_hurtip_error_test(
    array_invalid_object
    tests/arrays/array_invalid_object_test.hurtip
    "Index access requires an array"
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
