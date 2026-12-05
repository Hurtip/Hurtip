# Static analysis fixtures.
# Never execute this file.

# ruleid: hurtip-sec-013-cmake-process
execute_process(COMMAND echo test)

# ok: hurtip-sec-013-cmake-process
message(STATUS "Hurtip")

# ruleid: hurtip-sec-014-cmake-download
file(DOWNLOAD "https://example.com/test" "test.txt")

# ok: hurtip-sec-014-cmake-download
file(READ "test.txt" CONTENT)

# ruleid: hurtip-sec-015-cmake-external
FetchContent_Declare(example)

# ok: hurtip-sec-015-cmake-external
find_package(Python3 REQUIRED)

# ruleid: hurtip-sec-016-cmake-custom-command
add_custom_command(OUTPUT test.txt COMMAND echo test)

# ok: hurtip-sec-016-cmake-custom-command
add_executable(hurtip main.cpp)

# ruleid: hurtip-sec-017-cmake-file-removal
file(REMOVE_RECURSE "test-directory")

# ok: hurtip-sec-017-cmake-file-removal
file(MAKE_DIRECTORY "test-directory")
