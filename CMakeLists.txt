# Minimum CMake version required to build this project
cmake_minimum_required(VERSION 3.20)

# Define the project name, version, and language (CXX = C++)
project(CharacterProfile
    VERSION 1.0.0
    LANGUAGES CXX
)

# Use C++17 standard for std::exchange and other modern features
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Source files (excluding main.cpp so tests can provide their own entry point)
set(LIB_SOURCES
    src/Stats.cpp
    src/CharacterProfile.cpp
)

# Create an executable target from our source files
add_executable(${PROJECT_NAME}
    src/main.cpp
    ${LIB_SOURCES}
)

# Tell the compiler where to find our header files
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# ==================== Google Test ====================
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(run_tests
    tests/character_profile_test.cpp
    ${LIB_SOURCES}
)

target_include_directories(run_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(run_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
