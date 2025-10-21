cmake_minimum_required (VERSION 4.0)
project (CVEngine LANGUAGES CXX)
set (CMAKE_CXX_STANDARD 20)

SET (ENGINE_SOURCES
    core/platform/window.cpp
    core/platform/input.cpp
    gfx/texture_manager.cpp
    gfx/renderer.cpp
    scene/entities/cube.cpp
    scene/scene.cpp
    ui/button.cpp)

SET (ENGINE_HEADERS
    core/math/math_commons.h
    core/math/vec2.h
    core/math/vec3.h
    core/math/vec4.h
    core/math/mat4.h
    core/platform/inc/platform/window.h
    core/platform/inc/platform/input.h
    utils/timer.h
    gfx/inc/gfx/texture.h
    gfx/inc/gfx/texture_manager.h
    gfx/inc/gfx/quad.h
    gfx/inc/gfx/camera.h
    gfx/inc/gfx/renderer.h
    scene/inc/scene/transform.h
    scene/inc/scene/entity.h
    scene/inc/scene/update_context.h
    scene/inc/scene/scene.h
    scene/inc/scene/rail_path.h
    ui/button.h)

add_library (CVEngine STATIC
    ${ENGINE_SOURCES}
    ${ENGINE_HEADERS}
)

target_include_directories (CVEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

find_package (OpenCV REQUIRED)
target_link_libraries (CVEngine PUBLIC ${OpenCV_LIBS})

target_compile_options (CVEngine PRIVATE -Wall -Wextra -Wpedantic)

source_group (TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${ENGINE_SOURCES} ${ENGINE_HEADERS})