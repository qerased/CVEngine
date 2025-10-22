#ifndef BUTTON_H
#define BUTTON_H
#include <functional>
#include <opencv2/core/types.hpp>

#include "core/platform/inc/platform/input.h"

namespace eng::ui
{

struct button
{

    button (cv::Rect rect, std::string text) :
        rect_ (rect), text_ (text) {}

    void set_on_click (std::function<void ()> cb) {on_click_ = std::move(cb);}
    void update (core::platform::input_system & input);
    void draw (cv::Mat & frame) const;

    bool hovered () const { return hovered_; }
    bool pressed () const { return pressed_; }
    const std::string & text () const { return text_; }
    const cv::Rect & rect () const { return rect_; }

    void set_enabled (bool v) { enabled_ = v; }
    bool enabled () const { return enabled_; }

    void set_description (std::string v) { description_ = std::move (v); }
    const std::string & description () const { return description_; }

    float scale_; /// TODO: better to use getter/setter here
private:
    cv::Rect rect_;
    std::string text_;
    std::string description_;
    std::function<void ()> on_click_{};

    bool enabled_ {true};
    bool hovered_ {false};
    bool pressed_ {false};
};

}

#endif // BUTTON_H