#pragma once

#include <cmath>

namespace sgl
{
    struct Vec2
    {
        float x;
        float y;

        Vec2()
            : x(0.0f), y(0.0f)
        {
        }

        Vec2(float xValue, float yValue)
            : x(xValue), y(yValue)
        {
        }

        Vec2 operator+(const Vec2& other) const
        {
            return Vec2(
                x + other.x,
                y + other.y
            );
        }

        Vec2 operator-(const Vec2& other) const
        {
            return Vec2(
                x - other.x,
                y - other.y
            );
        }

        Vec2 operator*(float scalar) const
        {
            return Vec2(
                x * scalar,
                y * scalar
            );
        }

        Vec2 operator/(float scalar) const
        {
            return Vec2(
                x / scalar,
                y / scalar
            );
        }

        Vec2& operator+=(const Vec2& other)
        {
            x += other.x;
            y += other.y;

            return *this;
        }

        Vec2& operator-=(const Vec2& other)
        {
            x -= other.x;
            y -= other.y;

            return *this;
        }

        Vec2& operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;

            return *this;
        }

        Vec2& operator/=(float scalar)
        {
            x /= scalar;
            y /= scalar;

            return *this;
        }

        float length() const
        {
            return std::sqrt(
                x * x +
                y * y
            );
        }

        float lengthSquared() const
        {
            return
                x * x +
                y * y;
        }

        Vec2 normalized() const
        {
            float len = length();

            if (len == 0.0f)
            {
                return Vec2();
            }

            return Vec2(
                x / len,
                y / len
            );
        }

        void normalize()
        {
            float len = length();

            if (len == 0.0f)
            {
                return;
            }

            x /= len;
            y /= len;
        }

        float dot(const Vec2& other) const
        {
            return
                x * other.x +
                y * other.y;
        }
    };

    inline Vec2 operator*(
        float scalar,
        const Vec2& vec
    )
    {
        return Vec2(
            vec.x * scalar,
            vec.y * scalar
        );
    }
}