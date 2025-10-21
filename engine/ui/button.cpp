#include "button.h"

#include <opencv2/imgproc.hpp>

namespace eng::ui
{

void button::update (core::platform::input_system &input)
{
    hovered_ = rect_.contains (input.mouse_pos ());
    if (!enabled_) return;

    pressed_ = hovered_ && input.lmb_down ();
    if (pressed_ && on_click_)
        on_click_ ();
}

void button::draw (cv::Mat &frame) const
{
    const cv::Scalar bg = !enabled_  ? cv::Scalar (50, 50, 50)
                          : hovered_ ? cv::Scalar (80, 140, 230)
                                     : cv::Scalar (60, 60, 60);

    const cv::Scalar fg = cv::Scalar (230,230,230);

    const cv::Scalar brd = hovered_ ? cv::Scalar (180,220,255) : cv::Scalar (140,140,140);

    cv::rectangle (frame, rect_, bg, cv::FILLED, cv::LINE_AA);
    cv::rectangle (frame, rect_, brd, 1, cv::LINE_AA);

    int baseline = 0;
    double scale = 0.7;
    int thickness = 2;

    cv::Size tsz = cv::getTextSize (text_, cv::FONT_HERSHEY_SIMPLEX, scale, thickness, &baseline);

    cv::Point origin (rect_.x + (rect_.width - tsz.width)/2,
                    rect_.y + (rect_.height + tsz.height)/2 - 4);

    cv::putText(frame, text_, origin,
        cv::FONT_HERSHEY_SIMPLEX, scale, fg, thickness, cv::LINE_AA);
}



}
