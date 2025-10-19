#include "cube.h"

namespace eng::scene
{

cube::cube (std::string name, float size, gfx::material * material_all, gfx::material * per_face[6]) :
    entity (std::move (name), *material_all)
{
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

    local_models_[Front]  = mat4::mul (mat4::translate (vec3{0, 0, +h}), mat4::identity ());
    local_models_[Back]   = mat4::mul (mat4::translate (vec3{0, 0, -h}), mat4::rotateY (M_PI));
    local_models_[Left]   = mat4::mul (mat4::translate (vec3{-h, 0, 0}), mat4::rotateY (+M_PI / 2.));
    local_models_[Right]  = mat4::mul (mat4::translate (vec3{+h, 0, 0}), mat4::rotateY (-M_PI / 2.));
    local_models_[Top]    = mat4::mul (mat4::translate (vec3{0, +h, 0}), mat4::rotateX (-M_PI / 2.));
    local_models_[Bottom] = mat4::mul (mat4::translate (vec3{0, -h, 0}), mat4::rotateX (+M_PI / 2.));

    faces_[Front]  = base_quad (mat_for (Front));
    faces_[Back]   = base_quad (mat_for (Back));
    faces_[Left]   = base_quad (mat_for (Left));
    faces_[Right]  = base_quad (mat_for (Right));
    faces_[Top]    = base_quad (mat_for (Top));
    faces_[Bottom] = base_quad (mat_for (Bottom));

    for (int i = 0; i < 6; i++)
        faces_[i].model = local_models_[i];
}

void cube::set_world (const mat4 world)
{
    for (int i = 0; i < 6; i++)
        faces_[i].model = mat4::mul (world, local_models_[i]);
}

void cube::gather (std::vector<const gfx::quad*> & out)
{
    for (int i = 0; i < 6; i++)
        out.push_back (&faces_[i]);
}


}