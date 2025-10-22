#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <opencv2/opencv.hpp>

namespace eng::core::platform
{
    class window
    {
        using mouse_callback = std::function<void (int event, int x, int y, int flags)>;

        std::string title_;
        cv::Size size_;
        mouse_callback mouse_callback_{};

        static void mouse_trigger (int event, int x, int y, int flags, void * userdata);
      public:
        window(const std::string& title, unsigned int width, unsigned int height);
        ~window();

        void set_mouse_callback (mouse_callback callback);

        void show (const cv::Mat & frame);

        int poll_key (int delay_ms) const;

        cv::Size size () const;

        bool closed () const;

        void set_fullscreen ();
    };
}

#endif // WINDOW_H