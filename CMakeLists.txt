cmake_minimum_required(VERSION 4.0)
project(TimeManager)

set(CMAKE_CXX_STANDARD 14)

add_executable(TimeManager src/main.cpp
        src/task.h
        src/greedy.h
        src/greedy.cpp
        src/dp.h
        src/dp.cpp
        tests/test_greedy.cpp
        tests/test_dp.cpp
        tests/test_compare.cpp
        tests/test_utils.h
        tests/test_utils.cpp
        src/utils.h
        src/utils.cpp
        tests/tests.h
        src/scheduler.h
        tests/test_mass.cpp
)
add_executable(test_generator
        tools/test_generator.cpp)
target_include_directories(test_generator PRIVATE include)
