#pragma once

namespace sgl
{
    constexpr float PI =
        3.14159265358979323846f;

    constexpr float TWO_PI =
        6.28318530717958647692f;

    constexpr float HALF_PI =
        1.57079632679489661923f;

    constexpr float DEG2RAD =
        PI / 180.0f;

    constexpr float RAD2DEG =
        180.0f / PI;

    inline float radians(float degrees)
    {
        return degrees * DEG2RAD;
    }

    inline float degrees(float radians)
    {
        return radians * RAD2DEG;
    }
}