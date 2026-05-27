#pragma once

#include "sgl/math/mat3.h"
#include "sgl/math/vec2.h"

namespace sgl
{
    Mat3 makeTranslation(
        const Vec2& translation
    );

    Mat3 makeRotation(
        float radians
    );

    Mat3 makeScale(
        const Vec2& scale
    );

    Mat3 makeTRS(
        const Vec2& translation,
        float rotationRadians,
        const Vec2& scale
    );
}