#ifndef HUD_H
#define HUD_H

#include <opencv2/core.hpp>

#include "platform/input.h"
#include "gfx/camera.h"

class HUD
{
    using input_system = eng::core::platform::input_system;

    void draw_key (cv::Mat & frame, cv::Point pos, const char * label, bool is_down);
public:
    void draw (cv::Mat &frame, float fps, input_system & input);

    void draw_axes_gizmo (cv::Mat & frame, const cv::Size & screen,
                          const eng::gfx::camera & cam,
                          int size_px = 90, int margin = 12);
};

#endif // HUD_H