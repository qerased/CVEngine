#ifndef TRANSFORM_H
#define TRANSFORM_H
#include "core/math/mat4.h"
#include "core/math/vec3.h"

namespace eng::scene
{

struct transform
{
    using vec3 = core::math::vec3;
    using mat4 = core::math::mat4;

    vec3 position {0.f, 0.f, 0.f};
    vec3 rotation {0.f, 0.f, 0.f};
    vec3 scale    {1.f, 1.f, 1.f};

    transform () = default;
    transform (vec3 pos, vec3 rot, vec3 scale) :
        position (pos), rotation (rot), scale (scale) {}

    mat4 model_matrix () const
    {
        mat4 T  = mat4::translate (position);
        mat4 Rx = mat4::rotateX (rotation.x);
        mat4 Ry = mat4::rotateY (rotation.y);
        mat4 Rz = mat4::rotateZ (rotation.z);
        mat4 S  = mat4::scale (scale);

        return mat4::mul (T, mat4::mul (Rz, mat4::mul (
            Ry, mat4::mul (Rx, S))));
    }
};

}

#endif // TRANSFORM_H