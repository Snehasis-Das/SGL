#pragma once

#include <cstring>

#include "vec3.h"
#include "vec4.h"

namespace sgl
{
    struct Mat4
    {
        float m[4][4];

        Mat4()
        {
            std::memset(m, 0, sizeof(m));
        }

        static Mat4 identity()
        {
            Mat4 result;

            result.m[0][0] = 1.0f;
            result.m[1][1] = 1.0f;
            result.m[2][2] = 1.0f;
            result.m[3][3] = 1.0f;

            return result;
        }

        Mat4 operator*(const Mat4& other) const
        {
            Mat4 result;

            for (int row = 0; row < 4; row++)
            {
                for (int col = 0; col < 4; col++)
                {
                    for (int k = 0; k < 4; k++)
                    {
                        result.m[row][col] +=
                            m[row][k] *
                            other.m[k][col];
                    }
                }
            }

            return result;
        }

        Vec4 operator*(const Vec4& vec) const
        {
            float x =
                m[0][0] * vec.x +
                m[0][1] * vec.y +
                m[0][2] * vec.z +
                m[0][3] * vec.w;

            float y =
                m[1][0] * vec.x +
                m[1][1] * vec.y +
                m[1][2] * vec.z +
                m[1][3] * vec.w;

            float z =
                m[2][0] * vec.x +
                m[2][1] * vec.y +
                m[2][2] * vec.z +
                m[2][3] * vec.w;

            float w =
                m[3][0] * vec.x +
                m[3][1] * vec.y +
                m[3][2] * vec.z +
                m[3][3] * vec.w;

            return Vec4(
                x,
                y,
                z,
                w
            );
        }

        Vec3 operator*(const Vec3& vec) const
        {
            float x =
                m[0][0] * vec.x +
                m[0][1] * vec.y +
                m[0][2] * vec.z +
                m[0][3];

            float y =
                m[1][0] * vec.x +
                m[1][1] * vec.y +
                m[1][2] * vec.z +
                m[1][3];

            float z =
                m[2][0] * vec.x +
                m[2][1] * vec.y +
                m[2][2] * vec.z +
                m[2][3];

            float w =
                m[3][0] * vec.x +
                m[3][1] * vec.y +
                m[3][2] * vec.z +
                m[3][3];

            if (w != 0.0f)
            {
                x /= w;
                y /= w;
                z /= w;
            }

            return Vec3(
                x,
                y,
                z
            );
        }

        Mat4& operator*=(const Mat4& other)
        {
            *this = *this * other;

            return *this;
        }
    };
}