#ifndef BILLBOARD_H
#define BILLBOARD_H

#include "quad.h"

namespace eng::gfx
{

class billboard
{
public:

    static billboard make (float sizex, float sizey, std::shared_ptr<texture> tex_)
    {
        billboard b;
        b.quad_ = quad::make (sizex, sizey, tex_);
        return b;
    }

    void set_pos (core::math::vec3 new_pos)
    {
        pos_ = new_pos;
    }

    void update (core::math::vec3 look_at_pos)
    {
        const float dx = pos_.x - look_at_pos.x;
        const float dz = pos_.z - look_at_pos.z;

        const float new_y = std::atan2 (-dx, -dz);
        const core::math::mat4 R = core::math::mat4::rotateY (-new_y);
        const core::math::mat4 T = core::math::mat4::translate (pos_);
        quad_.model = core::math::mat4::mul (T, R);
    }

    const quad & get_quad () const
    {
        return quad_;
    }

private:
    quad quad_;
    core::math::vec3 pos_;
};


}

#endif // BILLBOARD_H