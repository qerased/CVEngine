#include <opencv2/highgui.hpp>

/// engine includes
#include "platform/window.h"
#include "utils/timer.h"

/// game includes
#include "game/game.h"

int main ()
{
    setenv("QT_LOGGING_RULES", "*=false", 1);
    std::srand (std::time ({}));

    eng::core::platform::window window ("test window", 1280, 720);
    window.set_fullscreen ();

    eng::core::platform::input_system input_system;
    window.set_mouse_callback ([&] (int event, int x, int y, int flags)
    {
       input_system.on_mouse (event, x, y, flags);
    });

    game_t game;
    game.init (window);

    eng::utils::timer timer {};

    cv::Mat frame {window.size (), CV_8UC3, cv::Scalar (0, 0, 0)};
    window.show (frame);

    bool running = true;
    while (running)
    {
        input_system.begin_frame ();

        int code = window.poll_key (1);
        if (code >= 0)
            input_system.on_key (code);

        if (window.closed ())
            running = false;

        if (game.want_to_exit ())
            running = false;

        if (!running) break;

        timer.tick ();

        game.update (timer.dt (), input_system);
        game.render (frame, timer.fps (), input_system);

        window.show (frame);
        input_system.end_frame ();
    }
}