#ifndef ENEMY_H
#define ENEMY_H
#include "entities/billboard.h"

struct enemy : eng::scene::billboard
{
    enemy (std::string name, eng::gfx::material mat, eng::scene::transform tr) :
        billboard (std::move (name), std::move (mat), std::move (tr)) {}

    void on_click() override
    {
        set_active (false);
    };
};

#endif // ENEMY_H