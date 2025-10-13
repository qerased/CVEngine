#include "game/game.h"

void game_t::init (window_t & window)
{
    screen_ = window.size ();
}

/// test render
void game_t::render (cv::Mat & frame, float fps)
{
    frame.setTo (cv::Scalar (255, 0, 0));
    std::string text = "FPS: " + std::to_string (fps);
    cv::putText (frame, text, cv::Point (50, 50), cv::FONT_HERSHEY_SIMPLEX,
            1, cv::Scalar (0, 255, 0), 2);
}

void game_t::update (float dt)
{
}