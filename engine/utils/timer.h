#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include "math_commons.h"

namespace eng::utils
{
    class timer
    {
        using clock = std::chrono::high_resolution_clock;

        float dt_{};
        float fps_{};
        clock::time_point last_{};

        bool first_ {};

    public:
        explicit timer () { reset (); }

        void reset ()
        {
            dt_ = 0.0f;
            fps_ = 0.0f;
            last_ = clock::now ();
            first_ = true;
        }

        void tick ()
        {
            auto elapsed = clock::now () - last_;
            dt_ = std::chrono::duration_cast<std::chrono::duration<float>> (elapsed).count ();
            if (dt_ <= min_for_division) dt_ = 1e-6;
            double t = 1.0f / dt_;

            if (first_) fps_ = t;
            else fps_ = 0.9 * fps_ + 0.1 * t;

            last_ = clock::now ();
        }

        float dt () const { return dt_; }
        float fps () const { return fps_; }
    };
}

#endif // TIMER_H