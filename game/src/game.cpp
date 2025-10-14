#include "game/game.h"

#include "gfx/gfx_helper.h"

void game_t::init (window_t & window)
{
    screen_ = window.size ();

    std::string path = std::string(RES_DIR) + "Bricks.jpg";
    bricks_ = texture_manager_.load (path);
}

/// test render
void game_t::render (cv::Mat & frame, float fps, input_system & input)
{
    frame.setTo (cv::Scalar (255, 0, 0));

    if (bricks_ && bricks_->valid ())
        draw_centered_sprite (frame, *bricks_, 0.3);

    hud_.draw (frame, fps, input);
}

void game_t::update (float dt, input_system & input)
{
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