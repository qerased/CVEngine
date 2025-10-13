#include <opencv2/highgui.hpp>

/// engine includes
#include "platform/window.h"
#include "utils/timer.h"

/// game includes
#include "game/game.h"

int main ()
{
    setenv("QT_LOGGING_RULES", "*=false", 1);

    eng::core::platform::window window ("test window", 1280, 720);

    game_t game;
    game.init (window);

    eng::utils::timer timer {};

    cv::Mat frame {window.size (), CV_8UC3, cv::Scalar (0, 0, 0)};
    window.show (frame);

    while (true)
    {
        game.update (timer.dt ());
        game.render (frame, timer.fps ());
        window.show (frame);
        cv::waitKey (1);
        timer.tick ();
    }
}