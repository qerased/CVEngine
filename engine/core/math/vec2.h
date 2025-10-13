#ifndef VEC2_H
#define VEC2_H

#include "math_commons.h"

namespace eng::core::math
{
    struct vec2
    {
        float x{}, y{};
        explicit
        vec2 (float x_ = 0., float y_ = 0.) : x{x_}, y{y_} {}

        vec2 operator+ (const vec2 &other) const
        {
            return vec2{x + other.x, y + other.y};
        }

        vec2 operator- (const vec2 &other) const
        {
            return vec2{x - other.x, y - other.y};
        }

        vec2 operator* (const float scalar) const
        {
            return vec2{x * scalar, y * scalar};
        }

        vec2 operator/ (const float scalar) const
        {
            assert (scalar > min_for_division);
            return vec2{x / scalar, y / scalar};
        }

        /// dot product
        float operator* (const vec2 &other) const
        {
            return x * other.x + y * other.y;
        }

        float length () const
        {
            return std::sqrt (x * x + y * y);
        }

        vec2 normalized () const
        {
            auto len = length ();
            if (len < min_for_division)
                return vec2{0., 0.};
            return *this / len;
        }
    };
}

#endif // VEC2_H