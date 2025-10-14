#include "game/game.h"

#include "gfx/gfx_helper.h"
#include "core/math/mat4.h"
#include "core/math/vec3.h"

void game_t::init (window_t & window)
{
    screen_ = window.size ();

    std::string path = std::string(RES_DIR) + "Bricks.jpg";
    bricks_ = texture_manager_.load (path);

    quad_ = quad::make (1.5f, 1.5f, bricks_);

    eng::core::math::mat4 model = eng::core::math::mat4::mul (
        eng::core::math::mat4::translate (eng::core::math::vec3{0.f, 0.8f, 0.f}),
        eng::core::math::mat4::rotateY (12.f)
    );
    quad_.model = model;

    float aspect = static_cast<float> (screen_.width) / screen_.height;
    camera_.set_perspective (60.f, aspect, 0.05f, 50.f);

    cam_pos    = eng::core::math::vec3 (0.f, 0.8f, 2.2f);
    cam_yaw_   = -M_PI * 0.5f;
    cam_pitch_ = 0.f;

    camera_.set_pose (cam_pos, cam_yaw_, cam_pitch_);

    renderer_ = std::make_unique<renderer> (screen_);
}

/// test render
void game_t::render (cv::Mat & frame, float fps, input_system & input)
{
    frame.setTo (cv::Scalar (30, 30, 30));

    /*
    if (bricks_ && bricks_->valid ())
        draw_centered_sprite (frame, *bricks_, 0.3);
    */

    if (renderer_)
        renderer_->draw_quad (frame, camera_, quad_);

    hud_.draw (frame, fps, input);
}

void game_t::update (float dt, input_system & input)
{
    /// TODO: use dt here maybe
    if (input.rmb_down ())
    {
        cv::Point d = input.mouse_delta ();
        cam_yaw_   +=  d.x * mouse_sensitivity_;
        cam_pitch_ += -d.y * mouse_sensitivity_;
    }

    camera_.set_pose (cam_pos, cam_yaw_, cam_pitch_);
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