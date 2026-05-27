#pragma once

#include <cmath>

namespace sgl
{
    struct Vec4
    {
        float x;
        float y;
        float z;
        float w;

        Vec4()
            : x(0.0f),
              y(0.0f),
              z(0.0f),
              w(0.0f)
        {
        }

        Vec4(
            float xValue,
            float yValue,
            float zValue,
            float wValue
        )
            : x(xValue),
              y(yValue),
              z(zValue),
              w(wValue)
        {
        }

        Vec4 operator+(const Vec4& other) const
        {
            return Vec4(
                x + other.x,
                y + other.y,
                z + other.z,
                w + other.w
            );
        }

        Vec4 operator-(const Vec4& other) const
        {
            return Vec4(
                x - other.x,
                y - other.y,
                z - other.z,
                w - other.w
            );
        }

        Vec4 operator*(float scalar) const
        {
            return Vec4(
                x * scalar,
                y * scalar,
                z * scalar,
                w * scalar
            );
        }

        Vec4 operator/(float scalar) const
        {
            return Vec4(
                x / scalar,
                y / scalar,
                z / scalar,
                w / scalar
            );
        }

        Vec4& operator+=(const Vec4& other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;

            return *this;
        }

        Vec4& operator-=(const Vec4& other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;

            return *this;
        }

        Vec4& operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            w *= scalar;

            return *this;
        }

        Vec4& operator/=(float scalar)
        {
            x /= scalar;
            y /= scalar;
            z /= scalar;
            w /= scalar;

            return *this;
        }

        float length() const
        {
            return std::sqrt(
                x * x +
                y * y +
                z * z +
                w * w
            );
        }

        float lengthSquared() const
        {
            return
                x * x +
                y * y +
                z * z +
                w * w;
        }

        Vec4 normalized() const
        {
            float len = length();

            if (len == 0.0f)
            {
                return Vec4();
            }

            return Vec4(
                x / len,
                y / len,
                z / len,
                w / len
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
            z /= len;
            w /= len;
        }

        float dot(const Vec4& other) const
        {
            return
                x * other.x +
                y * other.y +
                z * other.z +
                w * other.w;
        }
    };

    inline Vec4 operator*(
        float scalar,
        const Vec4& vec
    )
    {
        return Vec4(
            vec.x * scalar,
            vec.y * scalar,
            vec.z * scalar,
            vec.w * scalar
        );
    }
}