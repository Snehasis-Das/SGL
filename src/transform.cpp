#include "sgl/2D/transform.h"

#include <cmath>

namespace sgl
{
    // =========================================
    // Translation
    // =========================================

    Mat3 makeTranslation(
        const Vec2& translation
    )
    {
        Mat3 result =
            Mat3::identity();

        result.m[0][2] =
            translation.x;

        result.m[1][2] =
            translation.y;

        return result;
    }

    // =========================================
    // Rotation
    // =========================================

    Mat3 makeRotation(
        float radians
    )
    {
        Mat3 result =
            Mat3::identity();

        float c =
            std::cos(radians);

        float s =
            std::sin(radians);

        result.m[0][0] = c;
        result.m[0][1] = -s;

        result.m[1][0] = s;
        result.m[1][1] = c;

        return result;
    }

    // =========================================
    // Scale
    // =========================================

    Mat3 makeScale(
        const Vec2& scale
    )
    {
        Mat3 result =
            Mat3::identity();

        result.m[0][0] =
            scale.x;

        result.m[1][1] =
            scale.y;

        return result;
    }

    // =========================================
    // Combined TRS
    // =========================================

    Mat3 makeTRS(
        const Vec2& translation,
        float rotationRadians,
        const Vec2& scale
    )
    {
        Mat3 t =
            makeTranslation(
                translation
            );

        Mat3 r =
            makeRotation(
                rotationRadians
            );

        Mat3 s =
            makeScale(
                scale
            );

        return t * r * s;
    }
}