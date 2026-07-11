cmake_minimum_required(VERSION 4.2)
project(sort_test)

set(CMAKE_CXX_STANDARD 20)

add_executable(sort_test src/main.cpp
        src/utils/file_io.h
        src/utils/test.h
)

add_executable(test_read_array test/test_read_array.cpp
        src/utils/file_io.h)
