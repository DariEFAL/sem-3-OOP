cmake_minimum_required(VERSION 3.16)
project(lab-3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(book_set_lib
    src/book.cpp
    src/book_set.cpp
)
target_include_directories(book_set_lib PUBLIC src)

# Флаги компилятора для отладки
target_compile_options(book_set_lib PRIVATE
    -Wall -Wextra -Wpedantic -Wconversion
)

add_executable(program main.cpp)
target_link_libraries(program PRIVATE book_set_lib)

include(FetchContent)

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- Тесты ---
enable_testing()

add_executable(tests
    tests/tests.cpp
)
target_link_libraries(tests PRIVATE
    book_set_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)
