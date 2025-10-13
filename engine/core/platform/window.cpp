#include "inc/platform/window.h"

#include <opencv2/highgui.hpp>

namespace eng::core::platform
{

window::window (const std::string& title, unsigned int width, unsigned int height) :
    title_ (title),
    size_ (width, height)
{
    cv::namedWindow (title_, cv::WINDOW_AUTOSIZE);

    /// TODO: remove this later
    cv::Mat image = cv::Mat::zeros (size_, CV_8UC3);
    image.setTo (cv::Scalar (255, 0, 0));

    cv::putText (image, "Test Image", cv::Point (50, 50), cv::FONT_HERSHEY_SIMPLEX,
            1, cv::Scalar (0, 255, 0), 2);

    cv::imshow (title_, image);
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


}