#include "inc/scene/scene.h"

namespace eng::scene
{

void scene::update (update_context & context)
{
    for (auto & e : entities)
        if (e->is_active())
            e->update(context);
}

void scene::gather (std::vector<const gfx::quad *> & quads) const
{
    for (auto & e : entities)
        if (e->is_active())
            e->gather (quads);
}

void scene::gather_with_owners (std::vector<std::pair<const gfx::quad *, const entity *>> &out) const
{
    std::vector<const gfx::quad *> temp_quads;
    for (auto & e : entities)
    {
        if (!e->is_active()) continue;
        temp_quads.clear ();
        e->gather (temp_quads);
        for (auto & quad : temp_quads)
            out.emplace_back (quad, e.get ());
    }
}


}