#ifndef ENTITY_H
#define ENTITY_H

#include <memory>
#include <string>
#include <vector>

#include "transform.h"
#include "gfx/inc/gfx/quad.h"
#include "update_context.h"

namespace eng::scene
{

struct entity
{
    std::string name_;
    gfx::material mat_;
    transform transform_;

    explicit entity (std::string name) : name_ (std::move (name)) {}
    explicit entity (std::string name, gfx::material mat, transform transform_arg = {}) :
        name_ (std::move (name)),
        mat_ (mat),
        transform_ (transform_arg) {}

    virtual ~entity () = default;

    virtual void update (update_context & context) = 0;
    virtual void gather (std::vector<const gfx::quad *> & quads) = 0;

    virtual void on_hover_begin () { mouse_hovering_ = true; }
    virtual void on_hover_end   () { mouse_hovering_ = false; };
    virtual void on_click () = 0;
    bool is_hovered () const { return mouse_hovering_; }

    void set_active (bool v) { active_ = v; }
    bool is_active () const { return active_; }

    const std::string& get_name () const { return name_; }

    template <typename T, typename... Args>
    static std::unique_ptr<T> make (Args&&... args)
    {
        static_assert (std::is_base_of<entity, T>::value,
                        "T must derive from entity class");
        return std::make_unique<T> (std::forward<Args>(args)...);
    }

    virtual int get_hp () { return 0; }

private:
    bool active_ = true;
    bool mouse_hovering_ = false;
};

}

#endif // ENTITY_H