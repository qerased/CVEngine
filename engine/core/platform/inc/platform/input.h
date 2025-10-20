#ifndef INPUT_H
#define INPUT_H
#include <chrono>
#include <unordered_map>
#include <opencv2/core/types.hpp>

namespace eng::core::platform
{
    enum class Key
    {
        Unknown = 0,
        W, A, S, D, R,
        Esc
    };

    class input_system
    {
        using clock = std::chrono::steady_clock;

        struct key_state
        {
            bool pressed{false};
            bool is_down{false};
            clock::time_point last_seen{};
        };

        static Key map_keycode (int keycode);

        std::unordered_map<int, Key> key_map_;
        std::unordered_map<Key, key_state> states_map_;

        cv::Point mouse_pos_;

        bool rmb_down_ {false};
        bool lmb_down_ {false};
        cv::Point mouse_prev_pos_{};
        cv::Point mouse_delta_{};

        static constexpr int KEY_HOLD_TIMEOUT_MS = 100;
    public:
        void begin_frame ();
        void end_frame ();

        void on_key (int keycode);
        void on_mouse (int event, int x, int y, int flags);

        bool is_down (Key key) const;
        bool is_pressed (Key key) const;
        cv::Point mouse_pos () const { return mouse_pos_; }

        bool rmb_down () const { return rmb_down_; }
        bool lmb_down () const { return lmb_down_; }
        cv::Point mouse_delta () const { return mouse_delta_; }
    };
}

#endif // INPUT_H