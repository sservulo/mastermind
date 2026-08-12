cmake_minimum_required(VERSION 3.16)
project(mastermind CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(MASTERMIND_BUILD_TESTS "Build the unit test suite" ON)

add_subdirectory(src)

if(MASTERMIND_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
