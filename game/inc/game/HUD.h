#ifndef HUD_H
#define HUD_H

#include <opencv2/core.hpp>

class HUD
{
        void draw_key (cv::Mat &frame, cv::Point pos, const char * label);
    public:
        void draw (cv::Mat &frame, float fps);
};

#endif // HUD_H