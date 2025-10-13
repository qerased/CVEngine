#ifndef GAME_H
#define GAME_H

#include "platform/window.h"
#include "game/HUD.h"

class game_t
{
    using window_t = eng::core::platform::window;

    cv::Size screen_ {1280, 720};
    HUD hud_;

public:
    void init   (window_t & window);
    void render (cv::Mat & frame, float fps);
    void update (float dt);
};

#endif // GAME_H