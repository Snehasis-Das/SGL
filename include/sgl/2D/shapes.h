#pragma once

#include "sgl/core/color.h"
#include "sgl/math/vec2.h"
#include "sgl/math/mat3.h"
#include "sgl/2d/sprite.h"

namespace sgl
{
    void drawLine(
        const Vec2& start,
        const Vec2& end,
        const Color& color,
        const Mat3& transform =
            Mat3::identity()
    );

    void drawRect(
        const Vec2& position,
        const Vec2& size,
        const Color& color,
        bool filled = true,
        const Mat3& transform =
            Mat3::identity()
    );

    void drawCircle(
        const Vec2& center,
        float radius,
        const Color& color,
        bool filled = true,
        const Mat3& transform =
            Mat3::identity()
    );

    void drawTriangle(
        const Vec2& p1,
        const Vec2& p2,
        const Vec2& p3,
        const Color& color,
        bool filled = true,
        const Mat3& transform =
            Mat3::identity()
    );

    void drawPolygon(
        const Vec2* points,
        int pointCount,
        const Color& color,
        bool filled = true,
        const Mat3& transform =
            Mat3::identity()
    );

    void drawRect(
        const Vec2& position,
        const Vec2& size,

        const Sprite& sprite,

        const Mat3& transform =
            Mat3::identity()
    );

    void drawRect(
        const Vec2& position,
        const Vec2& size,

        const Sprite& sprite,

        const Vec2& uvMin,
        const Vec2& uvMax,

        const Mat3& transform =
            Mat3::identity()
    );

    void drawTriangle(
        const Vec2& p1,
        const Vec2& p2,
        const Vec2& p3,

        const Vec2& uv1,
        const Vec2& uv2,
        const Vec2& uv3,

        const Sprite& sprite,

        const Mat3& transform =
            Mat3::identity()
    );

    void drawCircle(
        const Vec2& center,
        float radius,

        const Sprite& sprite,

        const Mat3& transform =
            Mat3::identity()
    );

    void drawPolygon(
        const Vec2* points,
        const Vec2* uvs,

        int pointCount,

        const Sprite& sprite,

        const Mat3& transform =
            Mat3::identity()
    );
}