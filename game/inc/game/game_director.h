#ifndef GAME_DIRECTOR_H
#define GAME_DIRECTOR_H
#include "gfx/camera.h"
#include "scene/rail_path.h"

class game_director
{
public:
    explicit game_director (eng::gfx::camera & camera) : cam_ (camera) {}

    void set_path (const eng::scene::rail_path & path) { path_ = path; }
    void start ()
    {
        current_wp_ = 0;
        state_ = state::travel;
    }

    void update (float dt)
    {
        if (path_.empty ()) return;
        timer_ += dt;

        switch (state_)
        {
            case state::travel:    travel_step (dt); break;
            case state::encounter: encounter_step (dt); break;
            case state::wait:      wait_step (dt); break;
        }
    }


private:
    enum class state {travel, encounter, wait};

    eng::gfx::camera & cam_;
    eng::scene::rail_path path_;

    int current_wp_{0};
    state state_;
    float timer_{0.f};
    float hold_timer_{0.f};

    void travel_step (float dt)
    {

    }

    void encounter_step (float dt)
    {

    }

    void wait_step (float dt)
    {

    }
};

#endif // GAME_DIRECTOR_H