#include "inc/platform/input.h"

#include <opencv2/highgui.hpp>

namespace eng::core::platform
{
    void input_system::begin_frame ()
    {
        for (auto & kv : states_map_)
            kv.second.pressed = false;
        mouse_delta_ = {0, 0};
    }

    void input_system::end_frame ()
    {
        auto now = clock::now ();
        for (auto & kv : states_map_)
        {
            auto & state = kv.second;
            if (state.is_down)
            {
                auto ms = std::chrono::duration_cast<std::chrono::milliseconds> (now - state.last_seen).count ();
                if (ms > KEY_HOLD_TIMEOUT_MS)
                    state.is_down = false;
            }
        }
    }

    void input_system::on_key(int keycode)
    {
        if (keycode < 0) return;

        Key k = map_keycode (keycode);
        if (k == Key::Unknown) return;

        auto & state = states_map_[k];
        state.pressed = true;
        state.is_down = true;
        state.last_seen = clock::now ();
    }


    void input_system::on_mouse(int event, int x, int y, int /* flags */)
    {
        cv::Point curr = {x, y};
        if (rmb_down_) /// TODO: this is only works for rmb for now, do it smarter
            mouse_delta_ += curr - mouse_pos_;
        mouse_pos_ = curr;

        if (event == cv::EVENT_RBUTTONDOWN) rmb_down_ = true;
        if (event == cv::EVENT_RBUTTONUP)   rmb_down_ = false;

        if (event == cv::EVENT_LBUTTONDOWN) lmb_down_ = true;
        if (event == cv::EVENT_LBUTTONUP)   lmb_down_ = false;
    }

    bool input_system::is_pressed (Key k) const
    {
        auto it = states_map_.find (k);
        return it != states_map_.end () ? it->second.pressed : false;
    }

    bool input_system::is_down (Key k) const
    {
        auto it = states_map_.find (k);
        return it != states_map_.end () ? it->second.is_down : false;
    }

    Key input_system::map_keycode (int keycode)
    {
        switch (keycode)
        {
            case 27: return Key::Esc;
            case 'w': case 'W': return Key::W;
            case 'a': case 'A': return Key::A;
            case 's': case 'S': return Key::S;
            case 'd': case 'D': return Key::D;
            case 'r': case 'R': return Key::R;
            default: return Key::Unknown;
        }
    }


}