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
    float segment_t_ {0.f};

    void travel_step (float dt)
    {
        if (current_wp_ >= path_.count () - 1)
            return;

        const auto & wp0 = path_[current_wp_];
        const auto & wp1 = path_[current_wp_ + 1];

        float dist = (wp1.pos - wp0.pos).length ();
        float time = dist / wp1.speed;
        segment_t_ += dt / time;
        if (segment_t_ >= 1.f)
        {
            cam_.set_pose (wp1.pos, wp1.yaw, wp1.pitch);
            current_wp_++;
            segment_t_ = 0.f;
            hold_timer_ = wp1.hold_time;
            /// trigger encounter here
            state_ = state::encounter;
            return;
        }

        auto interpolate = [](float v1, float v2, float t)
        {
            return v1 * (1.f - t) + v2 * t;
        };

        eng::core::math::vec3 p = path_.interpolate_pos (current_wp_, current_wp_ + 1, segment_t_);
        float yaw = interpolate (wp0.yaw, wp1.yaw, segment_t_);
        float pitch = interpolate (wp0.pitch, wp1.pitch, segment_t_);
        cam_.set_pose (p, yaw, pitch);
    }

    void encounter_step (float dt)
    {
        state_ = state::wait;
        hold_timer_ = path_[current_wp_].hold_time;
    }

    void wait_step (float dt)
    {
        hold_timer_ -= dt;
        if (hold_timer_ <= 0.f) state_ = state::travel;
    }
};

#endif // GAME_DIRECTOR_H