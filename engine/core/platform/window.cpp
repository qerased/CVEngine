#include "inc/platform/window.h"

#include <opencv2/highgui.hpp>

namespace eng::core::platform
{

window::window (const std::string& title, unsigned int width, unsigned int height) :
    title_ (title),
    size_ (width, height)
{
    cv::namedWindow (title_, cv::WINDOW_NORMAL | cv::WINDOW_GUI_NORMAL);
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

void window::set_mouse_callback(mouse_callback callback)
{
    mouse_callback_ = std::move (callback);
    cv::setMouseCallback (title_, &mouse_trigger, this);
}

void window::mouse_trigger (int event, int x, int y, int flags, void * userdata)
{
    auto self = static_cast<window*> (userdata);
    if (self && self->mouse_callback_)
        self->mouse_callback_ (event, x, y, flags);
}

bool window::closed () const
{
    return cv::getWindowProperty (title_, cv::WND_PROP_VISIBLE) < 1;
}

void window::set_fullscreen ()
{
    cv::setWindowProperty (title_, cv::WND_PROP_FULLSCREEN, cv::WINDOW_FULLSCREEN);
}

}