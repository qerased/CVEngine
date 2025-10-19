#ifndef BILLBOARD_H
#define BILLBOARD_H

#include "gfx/quad.h"
#include "scene/entity.h"

namespace eng::scene
{

struct billboard : public entity
{
    explicit billboard (std::string name) : entity (std::move (name)) {};
    explicit billboard (std::string name, float sizex, float sizey, gfx::material mat) :
        entity (std::move (name), mat)
    {
        transform_.scale = core::math::vec3{sizex, sizey, 1.f};
        quad_ = gfx::quad::make (sizex, sizey, mat_.texture_);
    };

    void update (float dt) override
    {
        return update (dt, nullptr);
    }

    void update (float, const core::math::vec3 * const look_at_pos)
    {
        if (!look_at_pos) return;
        const float dx = transform_.position.x - look_at_pos->x;
        const float dz = transform_.position.z - look_at_pos->z;

        const float new_y = std::atan2 (-dx, -dz);
        transform_.rotation.y = -new_y;
    }

    void gather (std::vector<const gfx::quad *> & quads) override
    {
        quad_.model = transform_.model_matrix ();
        quad_.material_ = &mat_;
        quads.push_back (&quad_);
    }

private:
    gfx::quad quad_;
};


}

#endif // BILLBOARD_H