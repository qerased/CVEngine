cmake_minimum_required (VERSION 4.0)
project (TimeCrisis_pr LANGUAGES CXX)
set (CMAKE_CXX_STANDARD 20)

add_compile_options (-Wall -Wextra -Wpedantic)

add_subdirectory (engine)
add_subdirectory (game)

set (RESOURCES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resources")
add_definitions (-DRES_DIR="${RESOURCES_DIR}/")