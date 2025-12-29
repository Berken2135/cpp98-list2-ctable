cmake_minimum_required(VERSION 4.0)
project(List2)

set(CMAKE_CXX_STANDARD 98)

add_executable(List2 main.cpp
        CTable.cpp
        CTable.h)
