cmake_minimum_required(VERSION 3.20)

project(OOP_lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
else()
    message(FATAL_ERROR "This project requires GCC or Clang with AddressSanitizer support")
endif()

add_library(tree_core BinaryTree.cpp Node.cpp Product.cpp Criteria.cpp Selection.cpp)

target_include_directories(tree_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(main main.cpp)
target_link_libraries(main PRIVATE tree_core)

find_package(GTest REQUIRED)

add_executable(tree_tests gtests.cpp)

target_link_libraries(tree_tests PRIVATE tree_core GTest::gtest_main)

enable_testing()
add_test(NAME tree_tests COMMAND tree_tests)