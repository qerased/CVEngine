#ifndef GAME_DIRECTOR_H
#define GAME_DIRECTOR_H
#include "encounter.h"
#include "gfx/camera.h"
#include "scene/rail_path.h"

class game_director
{
public:
    explicit game_director (eng::gfx::camera & camera) : cam_ (camera) {}

    void set_path (const eng::scene::rail_path & path) { path_ = path; }

    void add_encounter (std::shared_ptr<encounter> e) { encounters_.push_back (std::move (e)); }

    void clear () { encounters_.clear (); }

    void start ()
    {
        if (path_.empty ()) return;

        current_wp_ = 0;
        state_ = state::travel;
        segment_t_ = 0.;

        const auto & wp0 = path_[0];
        cam_.set_pose (wp0.pos, wp0.yaw, wp0.pitch);
    }

    void update (const eng::scene::update_context & context)
    {
        const float dt = context.dt;

        if (path_.empty ()) return;
        timer_ += dt;

        switch (state_)
        {
            case state::travel:    travel_step (dt); break;
            case state::encounter: encounter_step (dt); break;
            case state::wait:      wait_step (dt); break;
            case state::finished:  break;
        }

        cam_.shake_.update (dt);
        cam_.set_pose (cam_.pos () + cam_.shake_.offset, cam_.yaw (), cam_.pitch());
    }

    bool is_finished () const { return state_ == state::finished; }

private:
    enum class state {travel, encounter, wait, finished};

    eng::gfx::camera & cam_;
    eng::scene::rail_path path_;
    std::vector<std::shared_ptr<encounter>> encounters_;

    int current_wp_{0};
    state state_;
    float timer_{0.f};
    float hold_timer_{0.f};
    float segment_t_ {0.f};

    void travel_step (float dt)
    {
        if (current_wp_ >= path_.count () - 1)
        {
            state_ = state::finished;
            return;
        }

        const auto & wp0 = path_[current_wp_];
        const auto & wp1 = path_[current_wp_ + 1];

        float pos_d = (wp1.pos - wp0.pos).length ();

        const float T = 3.f;
        float yaw_d = std::fabs (wp1.yaw - wp0.yaw) * T;
        float pitch_d = std::fabs (wp1.pitch - wp0.pitch) * T;

        float dist = std::max (pos_d, std::max (yaw_d, pitch_d));
        float time = dist / wp1.speed;
        segment_t_ += dt / time;
        if (segment_t_ >= 1.f)
        {
            cam_.set_pose (wp1.pos, wp1.yaw, wp1.pitch);
            current_wp_++;
            segment_t_ = 0.f;
            hold_timer_ = wp1.hold_time;
            trigger_encounter (current_wp_);
            state_ = state::encounter;
            return;
        }

        auto interpolate = [](float v1, float v2, float t)
        {
            return v1 * (1.f - t) + v2 * t;
        };

        eng::core::math::vec3 p {interpolate (wp0.pos.x, wp1.pos.x, segment_t_),
                                interpolate (wp0.pos.y, wp1.pos.y, segment_t_),
                                interpolate (wp0.pos.z, wp1.pos.z, segment_t_)};
        float yaw = interpolate (wp0.yaw, wp1.yaw, segment_t_);
        float pitch = interpolate (wp0.pitch, wp1.pitch, segment_t_);
        cam_.set_pose (p, yaw, pitch);
    }

    void encounter_step (float dt)
    {
        for (auto & e : encounters_)
           e->update ();

        bool all_cleared = true;
        for (auto & e : encounters_)
            if (!e->is_cleared () && e->is_active ())
            {
                all_cleared = false;
                break;
            }

        if (all_cleared)
        {
            state_ = state::wait;
            hold_timer_ = path_[current_wp_].hold_time;
        }
    }

    void wait_step (float dt)
    {
        hold_timer_ -= dt;
        if (hold_timer_ <= 0.f) state_ = state::travel;
    }

    void trigger_encounter (int index)
    {
        if (index >= static_cast<int> (encounters_.size ()))
            return;

        encounters_[index]->start ();
    }
};

#endif // GAME_DIRECTOR_H