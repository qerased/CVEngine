#ifndef GAME_H
#define GAME_H

#include "platform/window.h"
#include "platform/input.h"
#include "game/HUD.h"

class game_t
{
    using window_t = eng::core::platform::window;
    using input_system = eng::core::platform::input_system;

    cv::Size screen_ {1280, 720};
    HUD hud_;

public:
    void init   (window_t & window);
    void render (cv::Mat & frame, float fps, input_system & input);
    void update (float dt, input_system & input);
};

#endif // GAME_H