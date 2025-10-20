#ifndef ENCOUNTER_H
#define ENCOUNTER_H
#include <memory>

#include "enemy.h"

struct encounter
{

    encounter (std::string name) : name_ (std::move (name)) {}

    /// TODO: i don't like to use simple pointers here
    void add_enemy (enemy_entity * e)
    {
        e->set_active (false);
        enemies_.push_back (e);
    }

    void start ()
    {
        active_ = true;
        cleared_ = false;
        for (auto & e : enemies_)
        {
            e->set_active (true);
            e->trigger_popup ();
        }
    }

    void update ()
    {
        if (!active_ || cleared_) return;

        bool any_alive = false;
        for (auto & e : enemies_)
            if (e->is_active())
            {
                any_alive = true;
                break;
            }

        if (!any_alive) cleared_ = true;
    }

    bool is_cleared () const { return cleared_; }
    bool is_active  () const { return active_; }


private:
    std::string name_;
    std::vector<enemy_entity*> enemies_;
    bool active_{false};
    bool cleared_{false};
};

#endif // ENCOUNTER_H