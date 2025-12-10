cmake_minimum_required(VERSION 3.10)
project(queue_proga)

set(CMAKE_CXX_STANDARD 17)
include_directories(include)

add_executable(queue_proga 
    src/main.cpp 
    src/mapmemoryresource.cpp
)