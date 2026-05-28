#include "sgl/2D/shapes.h"
#include "sgl/math/constants.h"
#include "sgl/core/graphics.h"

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
}