#include "inc/platform/window.h"

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace eng::core::platform
{

window::window (const std::string& title, unsigned int width, unsigned int height) :
    title_ (title),
    width_ (width),
    height_ (height)
{
    cv::namedWindow (title_, cv::WINDOW_AUTOSIZE);

    /// TODO: remove this later
    cv::Mat image = cv::Mat::zeros (height_, width_, CV_8UC3);
    image.setTo (cv::Scalar (255, 0, 0));

    cv::putText (image, "Test Image", cv::Point (50, 50), cv::FONT_HERSHEY_SIMPLEX,
            1, cv::Scalar (0, 255, 0), 2);

    cv::imshow (title_, image);
}

window::~window ()
{
    cv::destroyWindow (title_);
}

}