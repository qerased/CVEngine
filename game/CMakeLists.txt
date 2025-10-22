cmake_minimum_required(VERSION 4.0)
project(TimeCrisis LANGUAGES CXX)
set (CMAKE_CXX_STANDARD 20)

set (GAME_SOURCES main.cpp
    src/game.cpp
    src/HUD.cpp)

add_executable (TimeCrisis ${GAME_SOURCES})

target_include_directories (TimeCrisis PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/engine/core/math
    ${CMAKE_SOURCE_DIR}/engine/core/platform/inc
    ${CMAKE_SOURCE_DIR}/engine/gfx/inc
    ${CMAKE_SOURCE_DIR}/engine/scene/
    ${CMAKE_SOURCE_DIR}/engine/scene/inc
    ${CMAKE_SOURCE_DIR}/engine/debug
)

find_package (OpenCV REQUIRED)
target_link_libraries (TimeCrisis PRIVATE CVEngine ${OpenCV_LIBS})

target_compile_definitions (TimeCrisis PRIVATE RES_DIR="${CMAKE_SOURCE_DIR}/resources/")

source_group (TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${GAME_SOURCES})