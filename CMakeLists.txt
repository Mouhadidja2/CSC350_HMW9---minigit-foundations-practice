cmake_minimum_required(VERSION 3.20)
project(MiniGitPractice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

# One small program per exercise. Each one is also a CTest test.
foreach(exercise ex5_index_file ex6_write_tests ex7_class ex8_exceptions)
    add_executable(${exercise} ${exercise}.cpp)
    add_test(NAME ${exercise} COMMAND ${exercise})
endforeach()

add_library(minigit_index src/IndexTable.cpp)
target_include_directories(minigit_index PUBLIC include)

if(BUILD_TESTING)
    add_executable(index_table_tests tests/IndexTableTests.cpp)
    target_link_libraries(index_table_tests PRIVATE minigit_index)
    add_test(NAME index_table_tests COMMAND index_table_tests)
endif()
