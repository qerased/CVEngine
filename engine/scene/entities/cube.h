#ifndef CUBE_H
#define CUBE_H
#include "gfx/inc/gfx/material.h"
#include "gfx/inc/gfx/quad.h"

namespace eng::scene
{

struct cube
{
    using mat4 = eng::core::math::mat4;

    enum face {Front = 0, Back, Left, Right, Top, Bottom};
    static cube make (float size, gfx::material * material_all = nullptr, gfx::material * per_face[6] = nullptr);

    void set_world (const mat4 world);
    void gather (std::vector<const gfx::quad*> & out) const;

    const gfx::quad & get_face (face f) const { return faces_[static_cast<int> (f)]; }
          gfx::quad & get_face (face f)       { return faces_[static_cast<int> (f)]; }

private:
    std::array<gfx::quad, 6> faces_;
    std::array<mat4, 6> local_models_;
};

}

#endif // CUBE_H