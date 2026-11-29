cmake_minimum_required(VERSION 3.15)
project(lab2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Domain model library ===
add_library(lab2_lib
    src/Common.cpp
    src/People.cpp
    src/Fleet.cpp
    src/Operations.cpp
    src/Commerce.cpp
    src/Services.cpp
    src/Management.cpp
)
target_include_directories(lab2_lib PUBLIC include)

# === Demo CLI ===
add_executable(lab2_cli src/demo.cpp)
target_link_libraries(lab2_cli PRIVATE lab2_lib)

# === Tests ===
option(LAB2_BUILD_TESTS "Build lab2 unit tests" ON)

if (LAB2_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(lab2_tests tests/test_airline.cpp)
    target_link_libraries(lab2_tests PRIVATE lab2_lib gtest gtest_main)

    include(GoogleTest)
    gtest_discover_tests(lab2_tests)
endif ()
