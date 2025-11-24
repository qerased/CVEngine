#ifndef ENEMY_H
#define ENEMY_H
#include "entities/billboard.h"

enum class enemy_state
{
    hidden, popup, exposed, popdown, hit, down
};

struct enemy_config
{
    float popup_time = 0.35f;
    float hide_time = 0.35f;
    float exposed_time = 2.f;
    int hp = 3;
    int score_on_kill = 100;
    eng::core::math::vec3 pop_direction {};
};

struct enemy_entity : eng::scene::entity
{

    enemy_entity (std::string name,
                  const eng::gfx::material &mat,
                  eng::scene::transform tr_,
                  enemy_config cfg = {}) :
    entity (std::move(name), mat, tr_),
    cfg_ (cfg),
    bb_ (eng::scene::billboard (name, mat, transform_))
    {
        hp_ = cfg.hp;
    }

    void update (eng::scene::update_context & context) override
    {
        if (!is_active ()) return;
        bb_.update (context);

        switch (state_)
        {
            case enemy_state::hidden:
                timer_ += context.dt;
                if (timer_ >= cfg_.hide_time)
                {
                    timer_ = 0.f;
                    state_ = enemy_state::popup;
                }
                break;
            case enemy_state::popup:
                timer_ += context.dt;
                popup_alpha_ = std::clamp (timer_ / cfg_.popup_time, 0.f, 1.f);
                apply_popup_offset ();
                if (timer_ > cfg_.popup_time)
                {
                    state_ = enemy_state::exposed;
                    timer_ = 0.f;
                }
                break;
            case enemy_state::popdown:
                timer_ += context.dt;
                popup_alpha_ = 1.f - std::clamp (timer_ / cfg_.popup_time, 0.f, 1.f);
                apply_popup_offset ();
                if (timer_ > cfg_.popup_time)
                {
                    state_ = enemy_state::hidden;
                    timer_ = 0.f;
                }
                break;
            case enemy_state::exposed:
                timer_ += context.dt;
                if (timer_ > cfg_.exposed_time)
                {
                    state_ = enemy_state::popdown;
                    popup_alpha_ = 0.f;
                    timer_ = 0.f;
                }
                break;
            case enemy_state::hit:
                timer_ += context.dt;
                if (timer_ >= 0.15f) // TODO: this can also be a cfg param, i.e. small delay
                {
                    state_ = enemy_state::down;
                    timer_ = 0.f;
                }
                break;
            case enemy_state::down:
                set_active (false);
                break;
        }
    }

    void gather (std::vector<const eng::gfx::quad *> &out)
    {
        bb_.gather (out);
    }

    void on_click() override
    {
        if (!is_active ()) return;
        if (state_ != enemy_state::exposed) return;

        if (hp_ > 0) hp_--;
        state_ = (hp_ <= 0) ? enemy_state::hit : enemy_state::exposed;
        timer_ = 0.f;
        pending_score += cfg_.score_on_kill;
        was_shooted_ = true;
    }

    int take_pending_score ()
    {
        if (!was_shooted_) return 0;

        int t = pending_score;
        pending_score = 0;
        return t;
    }

    void trigger_popup ()
    {
        state_ = enemy_state::popup;
        timer_ = 0.f;
    }

    int get_hp () override
    {
        return hp_;
    }

private:
    void apply_popup_offset ()
    {
        eng::core::math::vec3 pos = transform_.position;
        pos = pos + (cfg_.pop_direction * popup_alpha_);
        bb_.transform_.position = pos;;
    }

    enemy_config cfg_{};
    enemy_state state_{enemy_state::hidden};
    int hp_{1};

    float timer_{0.f};
    float popup_alpha_{0.f};
    bool hovered_{false};
    int pending_score{100};
    bool was_shooted_ {false};

    eng::scene::billboard bb_;
    eng::gfx::material mat_;
};

#endif // ENEMY_H