cmake_minimum_required(VERSION 3.30)
project(fraction)

include_directories("C:/boost_1_89_0")

set(CMAKE_CXX_STANDARD 20)

add_executable(fraction main.cpp
        fraction.cpp
        fraction.h)
