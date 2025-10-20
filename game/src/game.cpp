#include "game/game.h"

#include "gfx/gfx_helper.h"
#include "core/math/mat4.h"
#include "core/math/vec3.h"
#include "debug/debug_draw.h"
#include "game/enemy.h"

void game_t::init (window_t & window)
{
    screen_ = window.size ();

    setup_camera ();
    init_director ();

    texture_manager_ = std::make_shared<eng::gfx::texture_manager> ();
    load_textures ();
    init_scene ();

    hud_.init_hud (texture_manager_);
    renderer_ = std::make_unique<renderer> (screen_);
}

void game_t::init_director()
{
    director_ = std::make_unique<game_director> (camera_);

    eng::scene::rail_path path;
    path.add ({eng::core::math::vec3{0.f, 1.f, 3.f},
        0.f, 0.f, 1.0f, 1.0f});
    path.add ({eng::core::math::vec3{0.f, 1.f, 0.f},
        0.f, 0.f, 1.0f, 2.0f });
    path.add ({eng::core::math::vec3{0.f, 1.f, -3.f},
        -M_PI / 2., 0.f, 1.0f, 2.0f });

    director_->set_path (path);
    director_->start ();
}


void game_t::load_textures ()
{
    bricks_ = texture_manager_->load (std::string (RES_DIR) + "Bricks.jpg");
    planks_ = texture_manager_->load (std::string (RES_DIR) + "Planks.jpg");
    base_enemy_ = texture_manager_->load (std::string (RES_DIR) + "base_enemy.png");

    mat_bricks_ = eng::gfx::material::single (bricks_);
    mat_planks_ = eng::gfx::material::tiled  (planks_, 2, 2);
    mat_base_enemy = eng::gfx::material::single (base_enemy_);
}

void game_t::init_scene ()
{
    std::vector<eng::core::math::vec3> spawns =
    {
        eng::core::math::vec3{-2.5f, 0.0f, -3.5f},
        eng::core::math::vec3{ 0.0f, 0.0f, -4.2f},
        eng::core::math::vec3{ 3.0f, 0.0f, -3.2f}
    };

    for (int i = 0; i < 3; i++)
    {
        eng::scene::transform tr;
        tr.position = spawns[i];
        tr.scale = eng::core::math::vec3 (1.f, 1.4f, 1.f);
        scene_.emplace<enemy_entity> ("enemy", mat_base_enemy, tr);
    }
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

    /// gizmo debug
    eng::debug::debug_draw::draw_axes_gizmo (frame, screen_, camera_);
    eng::debug::debug_draw::show_grid_y (frame, screen_, camera_, 0);
    ///

    /*
    if (bricks_ && bricks_->valid ())
        draw_centered_sprite (frame, *bricks_, 0.3);
    */

    if (!renderer_)
        return;

    std::vector<const quad *> quads;
    scene_.gather (quads);

    const quad * hit_quad =
        renderer_->draw_quads (frame, camera_, quads, input.mouse_pos ());

    std::vector<std::pair <const quad *, eng::scene::entity *>> pairs;
    scene_.gather_with_owners (pairs);
    const auto it = std::find_if (pairs.begin (), pairs.end (),
        [hit_quad](const std::pair <const quad *, const eng::scene::entity *> &p){ return hit_quad == p.first; });

    for (const auto & p : pairs)
    {
        bool hovered = p.second->is_hovered ();

        if (hovered)
        {
            if (p.first == hit_quad)
            {
                if (input.lmb_down ())
                    p.second->on_click ();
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
                p.second->on_click ();
        }
    }

    /// TODO: update shooting critera here
    hud_.draw_game_hud (frame, input, input.lmb_down ());
    hud_.draw_debug_hud (frame, fps, input);
}

void game_t::update (float dt, input_system & input)
{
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

    // camera_.set_pose (cam_pos, cam_yaw_, cam_pitch_);

    /*
    cube_angle_ += dt * 0.8f;
    cube_->set_world (eng::core::math::mat4::mul (
        eng::core::math::mat4::translate (eng::core::math::vec3{0.f, 0.f, 0.f}),
        eng::core::math::mat4::rotateX (cube_angle_)));
    */

    for (auto & u : scene_.get_entities ()) {
        auto * enemy = dynamic_cast<enemy_entity*> (u.get ());
        if (!enemy) continue;
        score_ += enemy->take_pending_score ();
    }

    eng::scene::update_context context {dt, &input, &camera_, texture_manager_.get ()};
    scene_.update (context);
    director_->update (dt);
}



void game_t::draw_centered_sprite (cv::Mat & frame, const texture & texture, float scale)
{
    int tw = static_cast<int> (texture.width () * scale);
    int th = static_cast<int> (texture.height () * scale);

    tw = std::max (1, tw);
    th = std::max (1, th);

    int x = frame.cols / 2 - tw / 2;
    int y = frame.rows / 2 - th / 2;

    eng::gfx::blit_with_alpha (frame, texture.mat (), cv::Rect (x, y, tw, th));
}