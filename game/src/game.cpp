#include "game/game.h"

#include "core/math/mat4.h"
#include "core/math/vec3.h"
#include "debug/debug_draw.h"
#include "level_loader/level_loader.h"

#define ENABLE_MOVEMENT 0

void game_t::init (window_t & window)
{
    screen_ = window.size ();
    director_ = std::make_unique<game_director> (camera_);
    texture_manager_ = std::make_shared<eng::gfx::texture_manager> ();
    renderer_ = std::make_unique<renderer> (screen_);

    setup_camera ();
    load_scene ("levels/menu.level");

    hud_.init_hud (texture_manager_);
}

void game_t::load_scene (std::string scene_path)
{
    score_ = 0;
    scene_.clear ();
    director_->clear ();

    current_level_path_ = scene_path;

    level_data data = level_loader::load (
        std::string (RES_DIR) + scene_path,texture_manager_);

    if (data.is_menu_)
        mode_ = game_mode::menu;
    else
        mode_ = game_mode::playing;

    for (auto & e : data.geometry_)
        scene_.add (std::move (e));

    director_->set_path (data.path_);
    for (auto & e : data.encounters_)
        director_->add_encounter (std::move (e));

    director_->start ();

    menu_.clear ();
    for (auto & btn : data.buttons_)
        menu_.add_btn (btn);

    menu_.bind
    (
        [this](const std::string& path)
        {
            paction_ = pending_action::load_scene;
            pending_level_path_ = path;
        },
        [this]()
        {
            paction_ = pending_action::exit;
        }
    );
}

void game_t::setup_camera ()
{
    float aspect = static_cast<float> (screen_.width) / screen_.height;
    camera_.set_perspective (60.f, aspect, 0.1f, 50.f);

    cam_pos    = eng::core::math::vec3 (0.f, 0.8f, 2.2f);
    cam_yaw_   = -M_PI * 0.5f;
    cam_pitch_ = 0.f;

    camera_.set_pose (cam_pos, cam_yaw_, cam_pitch_);
}

void game_t::render (cv::Mat & frame, float fps, input_system & input)
{
    frame.setTo (cv::Scalar (30, 30, 30));

    if (mode_ == game_mode::results)
    {
        hud_.draw_results (frame, current_level_path_, score_);
    }

    menu_.draw (frame);

    if (mode_ != game_mode::playing)
        return;

    /// gizmo debug
    eng::debug::debug_draw::show_grid_y (frame, screen_, camera_, 0);
    ///

    if (!renderer_)
        return;

    std::vector<const quad *> quads;
    scene_.gather (quads);

    const quad * hit_quad =
        renderer_->draw_quads (frame, camera_, quads, input.mouse_pos ());

    std::vector<std::pair <const quad *, eng::scene::entity *>> pairs;
    scene_.gather_with_owners (pairs);

    int current_enemy_hp = 0;

    for (const auto & p : pairs)
    {
        bool hovered = p.second->is_hovered ();

        if (hovered)
        {
            if (p.first == hit_quad)
            {
                if (input.lmb_down ())
                {
                    p.second->on_click ();
                    current_enemy_hp = p.second->get_hp ();
                }
            }
            else
            {
                p.second->on_hover_end ();
            }
            continue;
        }

        /// not hovered
        if (p.first == hit_quad)
        {
            p.second->on_hover_begin ();
            if (input.lmb_down ())
            {
                p.second->on_click ();
                current_enemy_hp = p.second->get_hp ();
            }
        }
    }

    bool is_shooting = input.lmb_down ();
    if (is_shooting)
        camera_.shake_.trigger (0.05f, 0.2f, 69);

    hud_.draw_game_hud (frame, input, is_shooting, current_enemy_hp);
    hud_.draw_debug_hud (frame, fps, input);
    hud_.draw_score (frame, score_);


    eng::debug::debug_draw::draw_axes_gizmo (frame, screen_, camera_);
}

void game_t::update (float dt, input_system & input)
{
    switch (paction_)
    {
        case pending_action::load_scene:
            paction_ = pending_action::none;
            load_scene(pending_level_path_);
            break;
        case pending_action::exit:
            paction_ = pending_action::none;
            want_to_exit_ = true;
            break;
        case pending_action::none:
            break;
    }

    if (mode_ == game_mode::menu)
        menu_.update (input);

    if (input.is_pressed (eng::core::platform::Key::R))
    {
        load_scene (pending_level_path_);
        return;
    }

    if (input.is_pressed (eng::core::platform::Key::Esc))
    {
        load_scene ("levels/menu.level");
        return;
    }

    if (mode_ == game_mode::results)
    {
        results_t_ += dt;
        if (results_t_ >= results_wait_time_)
        {
            load_scene ("levels/menu.level");
            return;
        }
    }

    if (mode_ != game_mode::playing)
        return;

    /// it is disabled because we use director to move camera
#if ENABLE_MOVEMENT == 1
    if (input.rmb_down ())
    {
        cv::Point d = input.mouse_delta ();
        cam_yaw_   +=  d.x * mouse_sensitivity_;
        cam_pitch_ += -d.y * mouse_sensitivity_;
    }

    float cy = std::cos (cam_yaw_), sy = std::sin (cam_yaw_);
    eng::core::math::vec3 forward {cy, 0.f, sy};
    eng::core::math::vec3 right {-sy, 0.f, cy};

    eng::core::math::vec3 v{0.f, 0.f, 0.f};
    if (input.is_down (eng::core::platform::Key::W)) v += forward;
    if (input.is_down (eng::core::platform::Key::S)) v -= forward;
    if (input.is_down (eng::core::platform::Key::A)) v -= right;
    if (input.is_down (eng::core::platform::Key::D)) v += right;

    float len = v.length ();
    if (len > min_for_division) v = v * (1.f / len);

    cam_pos += v * move_speed_ * dt;

    camera_.set_pose (cam_pos, cam_yaw_, cam_pitch_);
#endif

    for (auto & u : scene_.get_entities ()) {
        auto * enemy = dynamic_cast<enemy_entity*> (u.get ());
        if (!enemy) continue;
        score_ += enemy->take_pending_score ();
    }

    score_ += score_ > 0 ? -1 : 0;

    eng::scene::update_context context {dt, &input, &camera_, texture_manager_.get ()};
    scene_.update (context);
    director_->update (context);

    if (director_->is_finished ())
    {
        mode_ = game_mode::results;
        results_t_ = 0.f;
    }
}