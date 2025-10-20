#ifndef SIMPLE_QUAD_H
#define SIMPLE_QUAD_H
#include "scene/entity.h"

namespace eng::scene
{

struct simple_quad : public eng::scene::entity
{
    explicit simple_quad (std::string name) : entity (std::move (name)) {};
    explicit simple_quad (std::string name, gfx::material mat, transform transform_arg) :
        entity (std::move (name), mat, transform_arg)
    {
        quad_ = gfx::quad::make (transform_.scale.x, transform_.scale.y, mat.texture_);
        quad_.model = transform_.model_matrix ();
    };

    void update (update_context & context) override {};

    void gather(std::vector<const gfx::quad *> &quads) override
    {
        quads.push_back (&quad_);
    };

    void on_click() override {};

private:
    gfx::quad quad_;
};

}
#endif // SIMPLE_QUAD_H