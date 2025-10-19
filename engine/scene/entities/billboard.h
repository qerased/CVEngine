#ifndef BILLBOARD_H
#define BILLBOARD_H

#include "gfx/quad.h"
#include "scene/entity.h"

namespace eng::scene
{

struct billboard : public entity
{
    explicit billboard (std::string name) : entity (std::move (name)) {};
    explicit billboard (std::string name, gfx::material mat, transform transform_arg) :
        entity (std::move (name), mat, transform_arg)
    {
        quad_ = gfx::quad::make (transform_.scale.x, transform_.scale.y, mat_.texture_);
    };

    void update (update_context & context) override
    {
        if (!context.camera) return;
        core::math::vec3 look_at_pos = context.camera->pos ();

        const float dx = transform_.position.x - look_at_pos.x;
        const float dz = transform_.position.z - look_at_pos.z;

        const float new_y = std::atan2 (-dx, -dz);
        transform_.rotation.y = -new_y;
    }

    void gather (std::vector<const gfx::quad *> & quads) override
    {
        quad_.model = transform_.model_matrix ();
        quad_.material_ = &mat_;
        quads.push_back (&quad_);
    }

    void on_click() override
    {
        set_active (false);
    };

private:
    gfx::quad quad_;
};


}

#endif // BILLBOARD_H