#ifndef MATH_DEFINES_H
#define MATH_DEFINES_H
#include <assert.h>
#include <math.h>

#define min_for_division 1e-16

namespace eng::core::math
{

inline float radians (float degrees)
{
    return degrees * (M_PI / 180.f);
}

inline float degrees (float radians)
{
    return radians * (180.f / M_PI);
}

}
#endif // MATH_DEFINES_H