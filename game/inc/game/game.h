#ifndef GAME_H
#define GAME_H

#include "platform/window.h"
#include "platform/input.h"
#include "game/HUD.h"

#include "gfx/texture_manager.h"

class game_t
{
    using window_t = eng::core::platform::window;
    using input_system = eng::core::platform::input_system;
    using texture = eng::gfx::texture;

    cv::Size screen_ {1280, 720};
    HUD hud_;

    eng::gfx::texture_manager texture_manager_;
    std::shared_ptr<texture> bricks_;

    void draw_centered_sprite (cv::Mat & frame, const texture & texture, float scale = 1.);
public:
    void init   (window_t & window);
    void render (cv::Mat & frame, float fps, input_system & input);
    void update (float dt, input_system & input);
};

#endif // GAME_H