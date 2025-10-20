#ifndef CAMERA_H
#define CAMERA_H

#include "core/math/mat4.h"
#include "core/math/vec3.h"

namespace eng::gfx
{

class camera
{
    using mat4 = core::math::mat4;
    using vec3 = core::math::vec3;

    mat4 view_ {mat4::identity ()};
    mat4 projection_ {mat4::identity ()};
    vec3 pos_ {0, 0, 0};

    float yaw_ {0.f};
    float pitch_ {0.f};

    float z_near_ {0.f};
    float z_far_ {0.f};

public:
    void set_perspective (float fov_y_deg, float aspect, float z_near, float z_far)
    {
        projection_ = mat4::perspective (fov_y_deg, aspect, z_near, z_far);
        z_near_ = z_near;
        z_far_ = z_far;
    }

    float z_near () const { return z_near_; }
    float z_far  () const { return z_far_;  }

    void set_pose (const vec3 & pos, float yaw_rad, float pitch_rad)
    {
        pos_ = pos;
        yaw_ = yaw_rad;
        pitch_ = pitch_rad;

        /// limit pitch
        const float lim = radians (89.f);
        if (pitch_ > lim)
            pitch_ = lim;
        if (pitch_ < -lim)
            pitch_ = -lim;

        auto fwd = forward ();

        view_ = mat4::look_at (pos_, pos_ + fwd, vec3{0, 1, 0});
    }

    const vec3 forward () const
    {
        return vec3 {
            std::cos (pitch_) * std::cos (yaw_),
            std::sin (pitch_),
            std::cos (pitch_) * std::sin (yaw_)
        };
    }

    const mat4 & view () const { return view_; }
    const mat4 & projection () const { return projection_; }
    const vec3 & pos () const { return pos_; }
    float yaw () const { return yaw_; }
    float pitch () const { return pitch_; }
};

}

#endif // CAMERA_H