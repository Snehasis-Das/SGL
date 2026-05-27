#pragma once

#include <cmath>

namespace sgl
{
    struct Vec3
    {
        float x;
        float y;
        float z;

        Vec3()
            : x(0.0f),
              y(0.0f),
              z(0.0f)
        {
        }

        Vec3(
            float xValue,
            float yValue,
            float zValue
        )
            : x(xValue),
              y(yValue),
              z(zValue)
        {
        }

        Vec3 operator+(const Vec3& other) const
        {
            return Vec3(
                x + other.x,
                y + other.y,
                z + other.z
            );
        }

        Vec3 operator-(const Vec3& other) const
        {
            return Vec3(
                x - other.x,
                y - other.y,
                z - other.z
            );
        }

        Vec3 operator*(float scalar) const
        {
            return Vec3(
                x * scalar,
                y * scalar,
                z * scalar
            );
        }

        Vec3 operator/(float scalar) const
        {
            return Vec3(
                x / scalar,
                y / scalar,
                z / scalar
            );
        }

        Vec3& operator+=(const Vec3& other)
        {
            x += other.x;
            y += other.y;
            z += other.z;

            return *this;
        }

        Vec3& operator-=(const Vec3& other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;

            return *this;
        }

        Vec3& operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;

            return *this;
        }

        Vec3& operator/=(float scalar)
        {
            x /= scalar;
            y /= scalar;
            z /= scalar;

            return *this;
        }

        float length() const
        {
            return std::sqrt(
                x * x +
                y * y +
                z * z
            );
        }

        float lengthSquared() const
        {
            return
                x * x +
                y * y +
                z * z;
        }

        Vec3 normalized() const
        {
            float len = length();

            if (len == 0.0f)
            {
                return Vec3();
            }

            return Vec3(
                x / len,
                y / len,
                z / len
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
        }

        float dot(const Vec3& other) const
        {
            return
                x * other.x +
                y * other.y +
                z * other.z;
        }

        Vec3 cross(const Vec3& other) const
        {
            return Vec3(
                y * other.z - z * other.y,
                z * other.x - x * other.z,
                x * other.y - y * other.x
            );
        }
    };

    inline Vec3 operator*(
        float scalar,
        const Vec3& vec
    )
    {
        return Vec3(
            vec.x * scalar,
            vec.y * scalar,
            vec.z * scalar
        );
    }
}