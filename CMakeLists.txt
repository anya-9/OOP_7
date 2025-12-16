cmake_minimum_required(VERSION 3.10)
project(FiguresLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

file(GLOB_RECURSE SRC_FILES "src/*.cpp")
file(GLOB_RECURSE INCLUDE_FILES "include/*.h")

add_executable(main main.cpp ${SRC_FILES})
target_include_directories(main PRIVATE include)

add_executable(tests test/tests01.cpp ${SRC_FILES})
target_link_libraries(tests PRIVATE gtest_main)
target_include_directories(tests PRIVATE include)

enable_testing()
add_test(NAME RunTests COMMAND tests)