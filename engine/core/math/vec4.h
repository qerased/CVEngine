#ifndef VEC4_H
#define VEC4_H
#include "math_commons.h"

namespace eng::core::math
{
    struct vec4
    {
        float x{}, y{}, z{}, w{};
        explicit
        vec4 (float x_ = 0, float y_ = 0, float z_ = 0, float w_ = 0) :
            x(x_), y(y_), z(z_), w(w_) {}

        vec4 operator+ (const vec4 &other) const
        {
            return vec4{x + other.x, y + other.y, z + other.z, w + other.w};
        }

        vec4 operator- (const vec4 &other) const
        {
            return vec4{x - other.x, y - other.y, z - other.z, w - other.w};
        }

        vec4 operator* (float scalar)
        {
            return vec4{x * scalar, y * scalar, z * scalar, w};
        }

        /// dot product
        float operator* (const vec4 &other) const
        {
            return x * other.x + y * other.y + z * other.z + w * other.w;
        }

        vec4 operator/ (float scalar) const
        {
            assert (scalar > min_for_division);
            return vec4{x / scalar, y / scalar, z / scalar, w / scalar};
        }

        float length () const
        {
            return std::sqrt (x * x + y * y + z * z + w * w);
        }
    };
}

#endif // VEC4_H