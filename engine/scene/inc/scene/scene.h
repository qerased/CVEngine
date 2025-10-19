#ifndef SCENE_H
#define SCENE_H
#include <memory>
#include <vector>

#include "entity.h"

namespace eng::scene
{

struct scene
{
    scene() = default;

    void add (std::unique_ptr<entity> e) { entities.push_back (std::move (e)); }
    void update (update_context & context);
    void gather (std::vector<const gfx::quad *> & quads) const;
    void gather_with_owners (std::vector<std::pair<const gfx::quad *, const entity *>> & out) const;

    const std::vector<std::unique_ptr<entity>> & get_entities () const { return entities; }

private:
    std::vector<std::unique_ptr<entity>> entities;
};

}

#endif // SCENE_H