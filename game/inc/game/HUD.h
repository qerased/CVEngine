#ifndef HUD_H
#define HUD_H

#include <opencv2/core.hpp>

#include "platform/input.h"

class HUD
{
    using input_system = eng::core::platform::input_system;

    void draw_key (cv::Mat &frame, cv::Point pos, const char * label, bool is_down);

public:
    void draw (cv::Mat &frame, float fps, input_system & input);
};

#endif // HUD_H