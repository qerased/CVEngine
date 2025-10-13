#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <opencv2/opencv.hpp>

namespace eng::core::platform
{
    class window
    {
        std::string title_;
        cv::Size size_;

      public:
        window(const std::string& title, unsigned int width, unsigned int height);
        ~window();

        void show (const cv::Mat & frame);

        int poll_key (int delay_ms) const;

        cv::Size size () const;
    };
}

#endif // WINDOW_H