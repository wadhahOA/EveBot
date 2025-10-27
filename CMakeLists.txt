cmake_minimum_required(VERSION 3.24)
project(Project_Eve C)

set(CMAKE_C_STANDARD 11)

add_executable(Project_Eve Eve1.c eve1.h)

target_link_libraries(Project_Eve m)
