#ifndef WINDOW_H
#define WINDOW_H

#include <string>

namespace eng::core::platform
{
    class window
    {
        std::string title_;
        unsigned int width_;
        unsigned int height_;

        public:
        window(const std::string& title, unsigned int width, unsigned int height);
        ~window();
    };
}

#endif // WINDOW_H