#ifndef HUD_H
#define HUD_H

#include "platform/input.h"
#include "gfx/camera.h"
#include "gfx/texture_manager.h"

class HUD
{
    using input_system = eng::core::platform::input_system;
    using texture = eng::gfx::texture;

    std::shared_ptr<eng::gfx::texture_manager> texture_manager_ {nullptr};
    std::shared_ptr<texture> crosshair_;
    std::shared_ptr<texture> muzzle_flash_;

    void draw_key (cv::Mat & frame, cv::Point pos, const char * label, bool is_down);
public:
    void init_hud (const std::shared_ptr<eng::gfx::texture_manager> & texture_manager);

    void draw_debug_hud (cv::Mat &frame, float fps, input_system & input);
    void draw_game_hud (cv::Mat & frame, input_system & input, bool shooting = false);

    void draw_axes_gizmo (cv::Mat & frame, const cv::Size & screen,
                          const eng::gfx::camera & cam,
                          int size_px = 90, int margin = 12);
};

#endif // HUD_H