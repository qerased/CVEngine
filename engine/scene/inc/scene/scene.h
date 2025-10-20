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

    template <typename T, typename... Args>
    T* emplace (Args&&... args)
    {
        auto ptr = std::make_unique<T> (std::forward<Args>(args)...);
        T* raw = ptr.get();
        entities.push_back (std::move(ptr));
        return raw;
    }

    void add (std::unique_ptr<entity> e) { entities.push_back (std::move (e)); }
    void update (update_context & context);
    void gather (std::vector<const gfx::quad *> & quads) const;
    void gather_with_owners (std::vector<std::pair<const gfx::quad *, entity *>> & out) const;

    void clear () { entities.clear (); }

    const std::vector<std::unique_ptr<entity>> & get_entities () const { return entities; }

private:
    std::vector<std::unique_ptr<entity>> entities;
};

}

#endif // SCENE_H