#include "inc/platform/window.h"

#include <opencv2/highgui.hpp>

namespace eng::core::platform
{

window::window (const std::string& title, unsigned int width, unsigned int height) :
    title_ (title),
    size_ (width, height)
{
    cv::namedWindow (title_, cv::WINDOW_AUTOSIZE);
}

window::~window ()
{
    cv::destroyWindow (title_);
}

cv::Size window::size () const
{
    return size_;
}

void window::show (const cv::Mat & frame)
{
    cv::imshow (title_, frame);
}

int window::poll_key (int delay_ms) const
{
    return cv::waitKeyEx (delay_ms);
}


}