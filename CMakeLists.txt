cmake_minimum_required(VERSION 3.10)
project(ArenaAllocator C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")

# Include directories
include_directories(include)

# Library
add_library(arena src/arena.c)

# Test framework
add_library(test_runner tests/test_runner.c)

# Tests
add_executable(test_arena tests/test_arena.c)
target_link_libraries(test_arena arena test_runner)

# Examples
add_executable(example_usage examples/example_usage.c)
target_link_libraries(example_usage arena)

# Enable testing
enable_testing()
add_test(NAME ArenaTests COMMAND test_arena)

# Custom target to build and run tests
add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS test_arena
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Building and running tests..."
)
