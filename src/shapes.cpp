#include "sgl/2D/shapes.h"
#include "sgl/math/constants.h"
#include "sgl/core/graphics.h"
#include "sgl/math/mathutils.h"

#include <cmath>
#include <algorithm>

namespace sgl
{
    // =========================================
    // Internal Helpers
    // =========================================

    static Vec2 applyTransform(
        const Vec2& point,
        const Mat3& transform
    )
    {
        return transform * point;
    }

    struct Vertex2D
    {
        Vec2 position;
        Vec2 uv;
    };

    static Color sampleSprite(
        const Sprite& sprite,
        float u,
        float v
    )
    {
        // =========================
        // Clamp UVs
        // =========================

        u = sgl::clamp(
            u,
            0.0f,
            1.0f
        );

        v = sgl::clamp(
            v,
            0.0f,
            1.0f
        );

        // =========================
        // Convert To Pixel Space
        // =========================

        int x =
            (int)(
                u *
                (sprite.getWidth() - 1)
            );

        int y =
            (int)(
                v *
                (sprite.getHeight() - 1)
            );

        return sprite.getPixel(x, y);
    }

    static Vertex2D lerpVertex(
        const Vertex2D& a,
        const Vertex2D& b,
        float t
    )
    {
        Vertex2D result;

        result.position.x =
            sgl::lerp(
                a.position.x,
                b.position.x,
                t
            );

        result.position.y =
            sgl::lerp(
                a.position.y,
                b.position.y,
                t
            );

        result.uv.x =
            sgl::lerp(
                a.uv.x,
                b.uv.x,
                t
            );

        result.uv.y =
            sgl::lerp(
                a.uv.y,
                b.uv.y,
                t
            );

        return result;
    }

    // =========================================
    // Internal Pixel Write
    // =========================================

    static void rasterPixel(
        int x,
        int y,
        const Color& color
    )
    {
        if (!inBounds(x, y))
        {
            return;
        }

        setPixelUnsafe(
            x,
            y,
            color
        );
    }

    // =========================================
    // Internal Horizontal Line
    // =========================================

    static void rasterHorizontalLine(
        int x1,
        int x2,
        int y,
        const Color& color
    )
    {
        if (y < 0 || y >= getHeight())
        {
            return;
        }

        if (x1 > x2)
        {
            std::swap(x1, x2);
        }

        x1 = std::max(x1, 0);
        x2 = std::min(
            x2,
            getWidth() - 1
        );

        for (int x = x1; x <= x2; x++)
        {
            setPixelUnsafe(
                x,
                y,
                color
            );
        }
    }

    static void rasterHorizontalLineTextured(
        int x1,
        int x2,
        int y,

        Vec2 uv1,
        Vec2 uv2,

        const Sprite& sprite
    )
    {

        if (
            y < 0
            ||
            y >= getHeight()
        )
        {
            return;
        }

        if (x1 > x2)
        {
            std::swap(x1, x2);
            std::swap(uv1, uv2);
        }

        int originalX1 = x1;
        int originalX2 = x2;

        x1 = sgl::clamp(
            x1,
            0,
            getWidth() - 1
        );

        x2 = sgl::clamp(
            x2,
            0,
            getWidth() - 1
        );

        if (x1 > x2) return;

        int dx = originalX2 - originalX1;

        if (dx == 0)
        {
            Color color =
                sampleSprite(
                    sprite,
                    uv1.x,
                    uv1.y
                );

            if (color.a > 0)
            {
                setPixelUnsafe(
                    x1,
                    y,
                    color
                );
            }

            return;
        }

        for (
            int x = x1;
            x <= x2;
            x++
        )
        {
            float t =
                (float)(
                    x - originalX1
                )
                /
                (float)dx;

            Vec2 uv;

            uv.x =
                sgl::lerp(
                    uv1.x,
                    uv2.x,
                    t
                );

            uv.y =
                sgl::lerp(
                    uv1.y,
                    uv2.y,
                    t
                );

            Color color =
                sampleSprite(
                    sprite,
                    uv.x,
                    uv.y
                );

            if (color.a == 0) continue;

            setPixelUnsafe(
                x,
                y,
                color
            );
        }
    }

    // =========================================
    // Internal Line Rasterizer
    // =========================================

    static void rasterLine(
        int x1,
        int y1,
        int x2,
        int y2,
        const Color& color
    )
    {
        int dx = std::abs(x2 - x1);
        int dy = std::abs(y2 - y1);

        int sx = (x1 < x2)
            ? 1
            : -1;

        int sy = (y1 < y2)
            ? 1
            : -1;

        int err = dx - dy;

        while (true)
        {
            rasterPixel(
                x1,
                y1,
                color
            );

            if (x1 == x2 &&
                y1 == y2)
            {
                break;
            }

            int e2 = err * 2;

            if (e2 > -dy)
            {
                err -= dy;
                x1 += sx;
            }

            if (e2 < dx)
            {
                err += dx;
                y1 += sy;
            }
        }
    }

    static void rasterFlatBottomTriangle(
        Vec2 v1,
        Vec2 v2,
        Vec2 v3,
        const Color& color
    )
    {
        float invSlope1 =
            (v2.x - v1.x) /
            (v2.y - v1.y);

        float invSlope2 =
            (v3.x - v1.x) /
            (v3.y - v1.y);

        int startY =
            (int)std::round(v1.y);

        int endY =
            (int)std::round(v2.y);

        for (
            int y = startY;
            y <= endY;
            y++
        )
        {
            float fy =
                (float)y;

            float curX1 =
                v1.x +
                (fy - v1.y)
                * invSlope1;

            float curX2 =
                v1.x +
                (fy - v1.y)
                * invSlope2;

            rasterHorizontalLine(
                (int)std::round(curX1),
                (int)std::round(curX2),
                y,
                color
            );
        }
    }

    static void rasterFlatTopTriangle(
        Vec2 v1,
        Vec2 v2,
        Vec2 v3,
        const Color& color
    )
    {
        float invSlope1 =
            (v3.x - v1.x) /
            (v3.y - v1.y);

        float invSlope2 =
            (v3.x - v2.x) /
            (v3.y - v2.y);

        int startY =
            (int)std::round(v1.y);

        int endY =
            (int)std::round(v3.y);

        for (
            int y = startY;
            y <= endY;
            y++
        )
        {
            float fy =
                (float)y;

            float curX1 =
                v1.x +
                (fy - v1.y)
                * invSlope1;

            float curX2 =
                v2.x +
                (fy - v2.y)
                * invSlope2;

            rasterHorizontalLine(
                (int)std::round(curX1),
                (int)std::round(curX2),
                y,
                color
            );
        }
    }

    static void rasterTriangle(
        Vec2 v1,
        Vec2 v2,
        Vec2 v3,
        const Color& color
    )
    {
        // =========================
        // Sort vertices by Y
        // =========================

        if (v2.y < v1.y)
        {
            std::swap(v1, v2);
        }

        if (v3.y < v1.y)
        {
            std::swap(v1, v3);
        }

        if (v3.y < v2.y)
        {
            std::swap(v2, v3);
        }

        // =========================
        // Flat Bottom
        // =========================

        if ((int)v2.y == (int)v3.y)
        {
            rasterFlatBottomTriangle(
                v1,
                v2,
                v3,
                color
            );

            return;
        }

        // =========================
        // Flat Top
        // =========================

        if ((int)v1.y == (int)v2.y)
        {
            rasterFlatTopTriangle(
                v1,
                v2,
                v3,
                color
            );

            return;
        }

        // =========================
        // General Triangle
        // Split into two
        // =========================

        float t =
            (v2.y - v1.y) /
            (v3.y - v1.y);

        Vec2 v4(
            v1.x +
            (v3.x - v1.x) * t,

            v2.y
        );

        rasterFlatBottomTriangle(
            v1,
            v2,
            v4,
            color
        );

        rasterFlatTopTriangle(
            v2,
            v4,
            v3,
            color
        );
    }

    static void rasterFlatBottomTriangleTextured(
        Vertex2D v1,
        Vertex2D v2,
        Vertex2D v3,

        const Sprite& sprite
    )
    {
        float invSlope1 =
            (v2.position.x - v1.position.x)
            /
            (v2.position.y - v1.position.y);

        float invSlope2 =
            (v3.position.x - v1.position.x)
            /
            (v3.position.y - v1.position.y);

        int startY =
            (int)std::round(
                v1.position.y
            );

        int endY =
            (int)std::round(
                v2.position.y
            );

        for (
            int y = startY;
            y <= endY;
            y++
        )
        {
            float fy =
                (float)y;

            float t1 =
                (fy - v1.position.y)
                /
                (v2.position.y - v1.position.y);

            float t2 =
                (fy - v1.position.y)
                /
                (v3.position.y - v1.position.y);

            float curX1 =
                v1.position.x +
                (
                    fy - v1.position.y
                ) * invSlope1;

            float curX2 =
                v1.position.x +
                (
                    fy - v1.position.y
                ) * invSlope2;

            Vec2 uvA;
            uvA.x =
                sgl::lerp(
                    v1.uv.x,
                    v2.uv.x,
                    t1
                );

            uvA.y =
                sgl::lerp(
                    v1.uv.y,
                    v2.uv.y,
                    t1
                );

            Vec2 uvB;
            uvB.x =
                sgl::lerp(
                    v1.uv.x,
                    v3.uv.x,
                    t2
                );

            uvB.y =
                sgl::lerp(
                    v1.uv.y,
                    v3.uv.y,
                    t2
                );

            rasterHorizontalLineTextured(
                (int)std::round(curX1),
                (int)std::round(curX2),
                y,

                uvA,
                uvB,

                sprite
            );
        }
    }

    static void rasterFlatTopTriangleTextured(
        Vertex2D v1,
        Vertex2D v2,
        Vertex2D v3,

        const Sprite& sprite
    )
    {
        float invSlope1 =
            (v3.position.x - v1.position.x)
            /
            (v3.position.y - v1.position.y);

        float invSlope2 =
            (v3.position.x - v2.position.x)
            /
            (v3.position.y - v2.position.y);

        int startY =
            (int)std::round(
                v1.position.y
            );

        int endY =
            (int)std::round(
                v3.position.y
            );

        for (
            int y = startY;
            y <= endY;
            y++
        )
        {
            float fy =
                (float)y;

            float t1 =
                (fy - v1.position.y)
                /
                (v3.position.y - v1.position.y);

            float t2 =
                (fy - v2.position.y)
                /
                (v3.position.y - v2.position.y);

            float curX1 =
                v1.position.x +
                (
                    fy - v1.position.y
                ) * invSlope1;

            float curX2 =
                v2.position.x +
                (
                    fy - v2.position.y
                ) * invSlope2;

            Vec2 uvA;
            uvA.x =
                sgl::lerp(
                    v1.uv.x,
                    v3.uv.x,
                    t1
                );

            uvA.y =
                sgl::lerp(
                    v1.uv.y,
                    v3.uv.y,
                    t1
                );

            Vec2 uvB;
            uvB.x =
                sgl::lerp(
                    v2.uv.x,
                    v3.uv.x,
                    t2
                );

            uvB.y =
                sgl::lerp(
                    v2.uv.y,
                    v3.uv.y,
                    t2
                );

            rasterHorizontalLineTextured(
                (int)std::round(curX1),
                (int)std::round(curX2),
                y,

                uvA,
                uvB,

                sprite
            );
        }
    }

    static void rasterTriangleTextured(
        Vertex2D v1,
        Vertex2D v2,
        Vertex2D v3,

        const Sprite& sprite
    )
    {
        // ====================================
        // Sort Vertices By Y
        // ====================================

        if (
            v2.position.y <
            v1.position.y
        )
        {
            std::swap(v1, v2);
        }

        if (
            v3.position.y <
            v1.position.y
        )
        {
            std::swap(v1, v3);
        }

        if (
            v3.position.y <
            v2.position.y
        )
        {
            std::swap(v2, v3);
        }

        // ====================================
        // Flat Bottom Triangle
        // ====================================

        if (
            (int)std::round(
                v2.position.y
            )
            ==
            (int)std::round(
                v3.position.y
            )
        )
        {
            rasterFlatBottomTriangleTextured(
                v1,
                v2,
                v3,

                sprite
            );

            return;
        }

        // ====================================
        // Flat Top Triangle
        // ====================================

        if (
            (int)std::round(
                v1.position.y
            )
            ==
            (int)std::round(
                v2.position.y
            )
        )
        {
            rasterFlatTopTriangleTextured(
                v1,
                v2,
                v3,

                sprite
            );

            return;
        }

        // ====================================
        // General Triangle
        // Split Into Two
        // ====================================

        float t =
            (
                v2.position.y -
                v1.position.y
            )
            /
            (
                v3.position.y -
                v1.position.y
            );

        Vertex2D splitVertex =
            lerpVertex(
                v1,
                v3,
                t
            );

        // ====================================
        // Rasterize Both Halves
        // ====================================

        rasterFlatBottomTriangleTextured(
            v1,
            v2,
            splitVertex,

            sprite
        );

        rasterFlatTopTriangleTextured(
            v2,
            splitVertex,
            v3,

            sprite
        );
    }

    // =========================================
    // Public Line API
    // =========================================

    void drawLine(
        const Vec2& start,
        const Vec2& end,
        const Color& color,
        const Mat3& transform
    )
    {
        Vec2 p1 =
            applyTransform(
                start,
                transform
            );

        Vec2 p2 =
            applyTransform(
                end,
                transform
            );

        rasterLine(
            (int)std::round(p1.x),
            (int)std::round(p1.y),

            (int)std::round(p2.x),
            (int)std::round(p2.y),

            color
        );
    }

    // =========================================
    // Rectangle
    // =========================================

    void drawRect(
        const Vec2& position,
        const Vec2& size,
        const Color& color,
        bool filled,
        const Mat3& transform
    )
    {
        Vec2 p1 =
            position;

        Vec2 p2(
            position.x + size.x,
            position.y
        );

        Vec2 p3(
            position.x + size.x,
            position.y + size.y
        );

        Vec2 p4(
            position.x,
            position.y + size.y
        );

        // =========================
        // Outline
        // =========================

        if (!filled)
        {
            drawLine(
                p1,
                p2,
                color,
                transform
            );

            drawLine(
                p2,
                p3,
                color,
                transform
            );

            drawLine(
                p3,
                p4,
                color,
                transform
            );

            drawLine(
                p4,
                p1,
                color,
                transform
            );

            return;
        }

        // =========================
        // Filled
        // =========================

        drawTriangle(
            p1,
            p2,
            p3,
            color,
            true,
            transform
        );

        drawTriangle(
            p1,
            p3,
            p4,
            color,
            true,
            transform
        );
    }

    // =========================================
    // Circle
    // =========================================

    void drawCircle(
        const Vec2& center,
        float radius,
        const Color& color,
        bool filled,
        const Mat3& transform
    )
    {
        constexpr int segmentCount = 32;

        Vec2 points[segmentCount];

        for (
            int i = 0;
            i < segmentCount;
            i++
        )
        {
            float angle =
                (
                    (float)i /
                    (float)segmentCount
                ) *
                sgl::TWO_PI;

            float x =
                center.x +
                std::cos(angle) * radius;

            float y =
                center.y +
                std::sin(angle) * radius;

            points[i] =
                Vec2(x, y);
        }

        drawPolygon(
            points,
            segmentCount,
            color,
            filled,
            transform
        );
    }

    // =========================================
    // Triangle
    // =========================================

    void drawTriangle(
        const Vec2& p1,
        const Vec2& p2,
        const Vec2& p3,
        const Color& color,
        bool filled,
        const Mat3& transform
    )
    {
        Vec2 tp1 =
            applyTransform(
                p1,
                transform
            );

        Vec2 tp2 =
            applyTransform(
                p2,
                transform
            );

        Vec2 tp3 =
            applyTransform(
                p3,
                transform
            );

        if (!filled)
        {
            rasterLine(
                (int)std::round(tp1.x),
                (int)std::round(tp1.y),

                (int)std::round(tp2.x),
                (int)std::round(tp2.y),

                color
            );

            rasterLine(
                (int)std::round(tp2.x),
                (int)std::round(tp2.y),

                (int)std::round(tp3.x),
                (int)std::round(tp3.y),

                color
            );

            rasterLine(
                (int)std::round(tp3.x),
                (int)std::round(tp3.y),

                (int)std::round(tp1.x),
                (int)std::round(tp1.y),

                color
            );

            return;
        }

        rasterTriangle(
            tp1,
            tp2,
            tp3,
            color
        );
    }

    // =========================================
    // Polygon
    // =========================================

    void drawPolygon(
        const Vec2* points,
        int pointCount,
        const Color& color,
        bool filled,
        const Mat3& transform
    )
    {
        if (pointCount < 2)
        {
            return;
        }

        // =========================
        // Outline
        // =========================

        if (!filled)
        {
            for (
                int i = 0;
                i < pointCount;
                i++
            )
            {
                int next =
                    (i + 1) %
                    pointCount;

                drawLine(
                    points[i],
                    points[next],
                    color,
                    transform
                );
            }

            return;
        }

        // =========================
        // Filled Convex Polygon
        // Triangle Fan
        // =========================

        for (
            int i = 1;
            i < pointCount - 1;
            i++
        )
        {
            drawTriangle(
                points[0],
                points[i],
                points[i + 1],
                color,
                true,
                transform
            );
        }
    }

    void drawTriangle(
        const Vec2& p1,
        const Vec2& p2,
        const Vec2& p3,

        const Vec2& uv1,
        const Vec2& uv2,
        const Vec2& uv3,

        const Sprite& sprite,

        const Mat3& transform
    )
    {
        // ====================================
        // Build Vertices
        // ====================================

        Vertex2D v1;
        v1.position =
            transform * p1;
        v1.uv =
            uv1;

        Vertex2D v2;
        v2.position =
            transform * p2;
        v2.uv =
            uv2;

        Vertex2D v3;
        v3.position =
            transform * p3;
        v3.uv =
            uv3;

        // ====================================
        // Rasterize
        // ====================================

        rasterTriangleTextured(
            v1,
            v2,
            v3,
            sprite
        );
    }

    // ============================================
    // Textured Rect
    // Full Texture
    // ============================================

    void drawRect(
        const Vec2& position,
        const Vec2& size,

        const Sprite& sprite,

        const Mat3& transform
    )
    {
        // ====================================
        // Default UVs
        // ====================================

        drawRect(
            position,
            size,

            sprite,

            Vec2(0.0f, 0.0f),
            Vec2(1.0f, 1.0f),

            transform
        );
    }

    // ============================================
    // Textured Rect
    // UV Region
    // ============================================

    void drawRect(
        const Vec2& position,
        const Vec2& size,

        const Sprite& sprite,

        const Vec2& uvMin,
        const Vec2& uvMax,

        const Mat3& transform
    )
    {
        // ====================================
        // Build Rectangle Corners
        // ====================================

        Vec2 p1 =
            position;

        Vec2 p2(
            position.x + size.x,
            position.y
        );

        Vec2 p3(
            position.x + size.x,
            position.y + size.y
        );

        Vec2 p4(
            position.x,
            position.y + size.y
        );

        // ====================================
        // UV Coordinates
        // ====================================

        Vec2 uv1(
            uvMin.x,
            uvMin.y
        );

        Vec2 uv2(
            uvMax.x,
            uvMin.y
        );

        Vec2 uv3(
            uvMax.x,
            uvMax.y
        );

        Vec2 uv4(
            uvMin.x,
            uvMax.y
        );

        // ====================================
        // Triangle 1
        // ====================================

        drawTriangle(
            p1,
            p2,
            p3,

            uv1,
            uv2,
            uv3,

            sprite,

            transform
        );

        // ====================================
        // Triangle 2
        // ====================================

        drawTriangle(
            p1,
            p3,
            p4,

            uv1,
            uv3,
            uv4,

            sprite,

            transform
        );
    }

    // ============================================
    // Textured Circle
    // ============================================

    void drawCircle(
        const Vec2& center,
        float radius,

        const Sprite& sprite,

        const Mat3& transform
    )
    {
        constexpr int segmentCount = 64;

        Vec2 points[segmentCount];
        Vec2 uvs[segmentCount];

        // ====================================
        // Generate Circle Points + UVs
        // ====================================

        for (
            int i = 0;
            i < segmentCount;
            i++
        )
        {
            float angle =
                (
                    (float)i
                    /
                    (float)segmentCount
                )
                *
                TWO_PI;

            float cosA =
                std::cos(angle);

            float sinA =
                std::sin(angle);

            // ================================
            // Position
            // ================================

            points[i] =
                Vec2(
                    center.x
                    +
                    cosA * radius,

                    center.y
                    +
                    sinA * radius
                );

            // ================================
            // UV Mapping
            // ================================

            uvs[i] =
                Vec2(
                    0.5f + 0.5f * cosA,
                    0.5f + 0.5f * sinA
                );
        }

        // ====================================
        // Render
        // ====================================

        drawPolygon(
            points,
            uvs,

            segmentCount,

            sprite,

            transform
        );
    }

    // ============================================
    // Textured Polygon
    // Convex Polygon Only
    // ============================================

    void drawPolygon(
        const Vec2* points,
        const Vec2* uvs,

        int pointCount,

        const Sprite& sprite,

        const Mat3& transform
    )
    {
        // ====================================
        // Safety
        // ====================================

        if (
            points == nullptr
            ||
            uvs == nullptr
            ||
            pointCount < 3
        )
        {
            return;
        }

        // ====================================
        // Triangle Fan
        // ====================================

        for (
            int i = 1;
            i < pointCount - 1;
            i++
        )
        {
            drawTriangle(
                points[0],
                points[i],
                points[i + 1],

                uvs[0],
                uvs[i],
                uvs[i + 1],

                sprite,

                transform
            );
        }
    }
}