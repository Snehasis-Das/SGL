#pragma once

#include <cmath>

namespace sgl
{
    template<typename T>
    inline T clamp(
        T value,
        T min,
        T max
    )
    {
        if (value < min)
            return min;

        if (value > max)
            return max;

        return value;
    }

    template<typename T>
    inline T lerp(
        T a,
        T b,
        float t
    )
    {
        return a + (b - a) * t;
    }

    inline float absf(float value)
    {
        return std::fabs(value);
    }

    inline float minf(
        float a,
        float b
    )
    {
        return (a < b)
            ? a
            : b;
    }

    inline float maxf(
        float a,
        float b
    )
    {
        return (a > b)
            ? a
            : b;
    }

    inline bool nearlyEqual(
        float a,
        float b,
        float epsilon = 0.0001f
    )
    {
        return absf(a - b) < epsilon;
    }
}