cmake_minimum_required(VERSION 3.20)
project(AIA_best_sort C)

set(CMAKE_C_STANDARD 23)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -march=native -funroll-loops")

add_executable(sort main.c)
