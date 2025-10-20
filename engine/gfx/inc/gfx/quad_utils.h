#ifndef QUAD_UTILS_H
#define QUAD_UTILS_H
#include "core/math/mat4.h"
#include "quad.h"
#include "core/math/vec3.h"


namespace eng::gfx
{

static inline core::math::vec3 transform_to_world (const core::math::mat4 & M,
                                                   const core::math::vec3 & p_local)
{
    float w = 1.0f;
    core::math::vec3 pw = M.transform_point(p_local, w);
    if (std::fabs(w) > 1e-8f) {
        pw = pw * (1.0f / w);
    }
    return pw;
}

static inline float dist3 (const core::math::vec3 & a, const core::math::vec3 & b)
{
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    const float dz = a.z - b.z;
    return std::sqrt (dx * dx + dy * dy + dz * dz);
}

float world_size_x (const quad & q)
{
    const auto & M = q.model;
    core::math::vec3 TL = transform_to_world (M, q.local[0]);
    core::math::vec3 TR = transform_to_world (M, q.local[1]);
    core::math::vec3 BR = transform_to_world (M, q.local[2]);
    core::math::vec3 BL = transform_to_world (M, q.local[3]);

    const float top  = dist3(TL, TR);
    const float bot  = dist3(BL, BR);
    return 0.5f * (top + bot);
}

float world_size_y (const quad & q)
{
    const auto & M = q.model;
    core::math::vec3 TL = transform_to_world (M, q.local[0]);
    core::math::vec3 TR = transform_to_world (M, q.local[1]);
    core::math::vec3 BR = transform_to_world (M, q.local[2]);
    core::math::vec3 BL = transform_to_world (M, q.local[3]);

    const float left  = dist3(TL, BL);
    const float right = dist3(TR, BR);
    return 0.5f * (left + right);
}

static inline core::math::vec3 bilerp (const core::math::vec3 & TL,
                                       const core::math::vec3 & TR,
                                       const core::math::vec3 & BR,
                                       const core::math::vec3 & BL,
                                       float s, float t)
{
    const float u = std::clamp(s, 0.0f, 1.0f);
    const float v = std::clamp(t, 0.0f, 1.0f);

    core::math::vec3 top
    {
        TL.x + (TR.x - TL.x) * u,
        TL.y + (TR.y - TL.y) * u,
        TL.z + (TR.z - TL.z) * u
    };

    core::math::vec3 bottom
    {
        BL.x + (BR.x - BL.x) * u,
        BL.y + (BR.y - BL.y) * u,
        BL.z + (BR.z - BL.z) * u
    };

    return core::math::vec3
    {
        top.x + (bottom.x - top.x) * v,
        top.y + (bottom.y - top.y) * v,
        top.z + (bottom.z - top.z) * v
    };
}

quad make_subquad(const quad& q, float s0, float t0, float s1, float t1)
{
    quad out;

    const auto & TL = q.local[0];
    const auto & TR = q.local[1];
    const auto & BR = q.local[2];
    const auto & BL = q.local[3];

    out.local[0] = bilerp (TL, TR, BR, BL, s0, t0); // TL
    out.local[1] = bilerp (TL, TR, BR, BL, s1, t0); // TR
    out.local[2] = bilerp (TL, TR, BR, BL, s1, t1); // BR
    out.local[3] = bilerp (TL, TR, BR, BL, s0, t1); // BL

    out.model = q.model;

    out.texture_  = q.texture_;
    out.material_ = q.material_;

    return out;
}

} // namespace eng::gfx

#endif // QUAD_UTILS_H