cmake_minimum_required(VERSION 4.0)
project(VirtualOn)

set(CMAKE_CXX_STANDARD 20)

find_package (OpenCV REQUIRED)
include_directories (${OpenCV_INCLUDE_DIRS})

add_executable (VirtualOn main.cpp)

target_link_libraries (VirtualOn ${OpenCV_LIBS})
