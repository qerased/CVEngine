#ifndef CUBE_H
#define CUBE_H
#include "material.h"
#include "quad.h"

namespace eng::gfx
{

struct cube
{
    using mat4 = eng::core::math::mat4;

    enum face {Front = 0, Back, Left, Right, Top, Bottom};
    static cube make (float size, material * material_all = nullptr, material * per_face[6] = nullptr);

    void set_world (const mat4 world);
    void gather (std::vector<const quad*> & out) const;

    const quad & get_face (face f) const { return faces_[static_cast<int> (f)]; }
          quad & get_face (face f)       { return faces_[static_cast<int> (f)]; }

private:
    std::array<quad, 6> faces_;
    std::array<mat4, 6> local_models_;
};

}

#endif // CUBE_H