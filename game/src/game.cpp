#include "game/game.h"

#include "gfx/gfx_helper.h"
#include "core/math/mat4.h"
#include "core/math/vec3.h"

void game_t::init (window_t & window)
{
    screen_ = window.size ();

    setup_camera ();

    texture_manager_ = std::make_shared<eng::gfx::texture_manager> ();
    load_textures ();
    init_quads ();

    hud_.init_hud (texture_manager_);
    renderer_ = std::make_unique<renderer> (screen_);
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

void game_t::init_quads ()
{
    /*
    quad_ = quad::make (1.5f, 1.5f, bricks_);
    quad_.material_ = &mat_bricks_;
    quad_.model = eng::core::math::mat4::mul (
        eng::core::math::mat4::translate (eng::core::math::vec3{0.f, 0.8f, 0.f}),
        eng::core::math::mat4::rotateY (12.f)
    );

    floor_ = quad::make (12.f, 12.f, planks_);
    floor_.material_ = &mat_planks_;
    floor_.model = eng::core::math::mat4::mul (
        eng::core::math::mat4::translate (eng::core::math::vec3{0.f, -3.f, 0.f}),
        eng::core::math::mat4::rotateX (-M_PI / 2.f));

    */
    cube_ = eng::scene::entity::make<cube> ("cube", 1.f, &mat_planks_, nullptr);
    cube_->set_world (eng::core::math::mat4::mul (
        eng::core::math::mat4::translate (eng::core::math::vec3{0.f, 0.f, 0.f}),
        eng::core::math::mat4::rotateX (0.)));

    enemies_.resize (3);
    eng::scene::update_context context {0., nullptr, &camera_, texture_manager_.get ()};
    for (int i = 0; i < 3; i++)
    {
        enemies_[i] = eng::scene::entity::make<billboard> ("enemy", 1.f, 1.5f, mat_base_enemy);
        enemies_[i]->transform_.position = eng::core::math::vec3 (2.f * (i - 1), 0.8f, 0.f);
        enemies_[i]->update (context);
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

    /*
    if (bricks_ && bricks_->valid ())
        draw_centered_sprite (frame, *bricks_, 0.3);
    */

    if (renderer_)
    {
        std::vector<const quad *> quads;
        // quads.push_back (&floor_);
        // quads.push_back (&quad_);
        // cube_->gather (quads);
        for (unsigned int i = 0; i < enemies_.size (); i++)
            enemies_[i]->gather (quads);

        const quad * hit_quad =
            renderer_->draw_quads (frame, camera_, quads, input.mouse_pos ());
    }

    /// TODO: update shooting critera here
    hud_.draw_game_hud (frame, input, input.lmb_down ());
    hud_.draw_debug_hud (frame, fps, input);
    hud_.draw_axes_gizmo (frame, screen_, camera_);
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

    camera_.set_pose (cam_pos, cam_yaw_, cam_pitch_);

    cube_angle_ += dt * 0.8f;
    cube_->set_world (eng::core::math::mat4::mul (
        eng::core::math::mat4::translate (eng::core::math::vec3{0.f, 0.f, 0.f}),
        eng::core::math::mat4::rotateX (cube_angle_)));

    eng::scene::update_context context {dt, &input, &camera_, texture_manager_.get ()};
    for (unsigned int i = 0; i < enemies_.size (); i++)
        enemies_[i]->update (context);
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