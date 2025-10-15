#ifndef QUAD_H
#define QUAD_H

#include <memory>

#include "material.h"
#include "core/math/mat4.h"
#include "texture.h"
#include "core/math/vec3.h"

namespace eng::gfx
{
    struct quad
    {
        core::math::vec3 local[4]; // TL TR BR BL
        core::math::mat4 model {core::math::mat4::identity()};
        std::shared_ptr<texture> texture_;
        material * material_ {nullptr};

        static quad make (float width, float height, std::shared_ptr<texture> texture)
        {
            quad q;
            float hw = width * 0.5;
            float hh = height * 0.5;

            q.local[0] = core::math::vec3{-hw,  hh, 0.0f}; // TL
            q.local[1] = core::math::vec3{ hw,  hh, 0.0f}; // TR
            q.local[2] = core::math::vec3{ hw, -hh, 0.0f}; // BR
            q.local[3] = core::math::vec3{-hw, -hh, 0.0f}; // BL
            q.texture_ = std::move (texture);
            return q;
        }
    };
}

#endif // QUAD_H