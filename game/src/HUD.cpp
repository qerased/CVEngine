#include "game/HUD.h"

#include <opencv2/imgproc.hpp>

void HUD::draw (cv::Mat &frame, float fps)
{
    /// FPS
    char buf[64];
    std::snprintf(buf, sizeof(buf), "FPS: %.1f", fps);
    cv::putText (frame, buf, {10, 25}, cv::FONT_HERSHEY_SIMPLEX,
        0.7, cv::Scalar(255, 255, 255), 2, cv::LINE_AA);

    /// KEYS
    cv::Point base (10, frame.rows - 100);
    draw_key (frame, base + cv::Point(40, 0), "W");
    draw_key (frame, base + cv::Point(0, 40), "A");
    draw_key (frame, base + cv::Point(40, 40), "S");
    draw_key (frame, base + cv::Point(80, 40), "D");
}

void HUD::draw_key (cv::Mat &frame, cv::Point pos, const char * label)
{
    cv::Rect r (pos.x, pos.y, 36, 36);
    cv::Scalar bg = cv::Scalar(60, 60, 60);

    cv::rectangle (frame, r, bg, cv::FILLED, cv::LINE_AA);
    cv::rectangle (frame, r, {180, 180, 180}, 1, cv::LINE_AA);

    int baseline = 0;
    cv::Size size = cv::getTextSize (label, cv::FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseline);
    cv::Point tp (r.x + (r.width - size.width) / 2, r.y + (r.height - size.height) / 2 + 5);
    cv::putText (frame, label, tp, cv::FONT_HERSHEY_SIMPLEX, 0.5, {230, 230, 230}, 1, cv::LINE_AA);
}