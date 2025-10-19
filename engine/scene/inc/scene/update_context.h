#ifndef UPDATE_CONTEXT_H
#define UPDATE_CONTEXT_H

#include "core/platform/inc/platform/input.h"
#include "gfx/inc/gfx/camera.h"
#include "gfx/inc/gfx/texture_manager.h"

namespace eng::scene
{

struct update_context
{
    float dt{0.f};

    const core::platform::input_system * input {nullptr};
    const gfx::camera * camera {nullptr};
    const gfx::texture_manager * texture_manager {nullptr};
};

}

#endif // UPDATE_CONTEXT_H