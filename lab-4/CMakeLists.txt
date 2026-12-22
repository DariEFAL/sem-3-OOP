cmake_minimum_required(VERSION 3.20)
project(lab4_transport LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(transport_lib
    src/Transport.cpp
    src/Car.cpp
    src/Train.cpp
    src/Plane.cpp
    src/TransportCollection.cpp
)

target_include_directories(transport_lib PUBLIC include)

target_compile_options(transport_lib PRIVATE
    -Wall -Wextra -Wpedantic
)

option(ENABLE_SANITIZERS "Enable Address and Undefined Behavior sanitizers" ON)
if(ENABLE_SANITIZERS AND NOT MSVC)
    target_compile_options(transport_lib PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(transport_lib PUBLIC -fsanitize=address,undefined)
endif()

add_executable(program main.cpp)
target_link_libraries(program PRIVATE transport_lib)

include(FetchContent)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/googletest-1.14.0.zip")
    FetchContent_Declare(googletest
        URL "${CMAKE_CURRENT_SOURCE_DIR}/googletest-1.14.0.zip"
    )
else()
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
endif()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE
    transport_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)