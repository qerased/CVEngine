#ifndef VEC3_H
#define VEC3_H
#include "math_commons.h"

namespace eng::core::math
{
    struct vec3
    {
        float x{}, y{}, z{};
        explicit
        vec3 (float x_ = 0., float y_ = 0., float z_ = 0.) : x{x_}, y{y_}, z{z_} {}

        vec3 operator+ (const vec3 &other) const
        {
            return vec3{x + other.x, y + other.y, z + other.z};
        }

        vec3 operator- (const vec3 &other) const
        {
            return vec3{x - other.x, y - other.y, z - other.z};
        }

        vec3 operator* (float scalar) const
        {
            return vec3{x * scalar, y * scalar, z * scalar};
        }

        vec3 operator/ (float scalar) const
        {
            assert (scalar > min_for_division);
            return vec3{x / scalar, y / scalar, z / scalar};
        }

        /// dot product
        float operator* (const vec3 &other) const
        {
            return x * other.x + y * other.y + z * other.z;
        }

        vec3 cross (const vec3 &other) const
        {
            return vec3{
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
            };
        }

        float length () const
        {
            return std::sqrt (x * x + y * y + z * z);
        }

        vec3 normalized () const
        {
            auto len = length ();
            if (len < min_for_division)
                return vec3{0, 0, 0};
            return *this / len;
        }
    };
}

#endif // VEC3_H