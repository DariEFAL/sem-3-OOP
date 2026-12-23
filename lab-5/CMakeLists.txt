cmake_minimum_required(VERSION 3.20)
project(lab5_bst LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

add_library(bst_lib
    src/Patient.cpp
    src/Criterion.cpp
    src/Selection.cpp
    src/PatientTree.cpp
)
target_include_directories(bst_lib PUBLIC include)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE bst_lib)

include(FetchContent)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/googletest-1.14.0.zip")
    FetchContent_Declare(googletest
        URL "${CMAKE_CURRENT_SOURCE_DIR}/googletest-1.14.0.zip"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
else()
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
endif()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE bst_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)
