#include "game/game.h"

void game_t::init (window_t & window)
{
    screen_ = window.size ();
}

/// test render
void game_t::render (cv::Mat & frame, float fps, input_system & input)
{
    frame.setTo (cv::Scalar (255, 0, 0));
    hud_.draw (frame, fps, input);
}

void game_t::update (float dt, input_system & input)
{
}