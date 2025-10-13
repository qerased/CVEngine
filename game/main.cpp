#include <opencv2/highgui.hpp>

#include "platform/window.h"

int main ()
{
    setenv("QT_LOGGING_RULES", "*=false", 1);

    eng::core::platform::window win ("test window", 300, 500);
    cv::waitKey (0);
}