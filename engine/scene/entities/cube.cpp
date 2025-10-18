#include "cube.h"

namespace eng::scene
{

cube cube::make (float size, gfx::material * material_all, gfx::material * per_face[6])
{
    cube c;
    const float h = size * 0.5f;

    auto mat_for = [&] (int index)
    {
        if (per_face) return per_face[index];
        return material_all;
    };

    auto base_quad = [&] (gfx::material * m)
    {
        gfx::quad q = gfx::quad::make (size, size, (m && m->texture_) ? m->texture_ : nullptr);
        q.material_ = m;
        return q;
    };

    using vec3 = core::math::vec3;

    c.local_models_[Front]  = mat4::mul (mat4::translate (vec3{0, 0, +h}), mat4::identity ());
    c.local_models_[Back]   = mat4::mul (mat4::translate (vec3{0, 0, -h}), mat4::rotateY (M_PI));
    c.local_models_[Left]   = mat4::mul (mat4::translate (vec3{-h, 0, 0}), mat4::rotateY (+M_PI / 2.));
    c.local_models_[Right]  = mat4::mul (mat4::translate (vec3{+h, 0, 0}), mat4::rotateY (-M_PI / 2.));
    c.local_models_[Top]    = mat4::mul (mat4::translate (vec3{0, +h, 0}), mat4::rotateX (-M_PI / 2.));
    c.local_models_[Bottom] = mat4::mul (mat4::translate (vec3{0, -h, 0}), mat4::rotateX (+M_PI / 2.));

    c.faces_[Front]  = base_quad (mat_for (Front));
    c.faces_[Back]   = base_quad (mat_for (Back));
    c.faces_[Left]   = base_quad (mat_for (Left));
    c.faces_[Right]  = base_quad (mat_for (Right));
    c.faces_[Top]    = base_quad (mat_for (Top));
    c.faces_[Bottom] = base_quad (mat_for (Bottom));

    for (int i = 0; i < 6; i++)
        c.faces_[i].model = c.local_models_[i];

    return c;
}

void cube::set_world (const mat4 world)
{
    for (int i = 0; i < 6; i++)
        faces_[i].model = mat4::mul (world, local_models_[i]);
}

void cube::gather (std::vector<const gfx::quad*> & out) const
{
    for (int i = 0; i < 6; i++)
        out.push_back (&faces_[i]);
}


}