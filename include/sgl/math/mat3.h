#pragma once

#include <cstring>

#include "vec2.h"

namespace sgl
{
    struct Mat3
    {
        float m[3][3];

        Mat3()
        {
            std::memset(m, 0, sizeof(m));
        }

        static Mat3 identity()
        {
            Mat3 result;

            result.m[0][0] = 1.0f;
            result.m[1][1] = 1.0f;
            result.m[2][2] = 1.0f;

            return result;
        }

        Mat3 operator*(const Mat3& other) const
        {
            Mat3 result;

            for (int row = 0; row < 3; row++)
            {
                for (int col = 0; col < 3; col++)
                {
                    for (int k = 0; k < 3; k++)
                    {
                        result.m[row][col] +=
                            m[row][k] *
                            other.m[k][col];
                    }
                }
            }

            return result;
        }

        Vec2 operator*(const Vec2& vec) const
        {
            float x =
                m[0][0] * vec.x +
                m[0][1] * vec.y +
                m[0][2];

            float y =
                m[1][0] * vec.x +
                m[1][1] * vec.y +
                m[1][2];

            return Vec2(x, y);
        }

        Mat3& operator*=(const Mat3& other)
        {
            *this = *this * other;

            return *this;
        }
    };
}