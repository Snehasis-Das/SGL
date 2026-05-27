#include <sgl/core/graphics.h>

#include <sgl/2d/shapes.h>
#include <sgl/2d/transform.h>

#include <sgl/math/constants.h>

#include <cmath>

int main()
{
    sgl::createWindow(
        1280,
        720,
        "SGL Transform Demo"
    );

    float angle = 0.0f;

    while (sgl::running())
    {
        sgl::processEvents();

        // =====================================
        // Background
        // =====================================

        sgl::clear(
            sgl::Color(
                10,
                10,
                20
            )
        );

        // =====================================
        // Animated Global Rotation
        // =====================================

        angle += 0.001f;

        // =====================================
        // Central Flower Pattern
        // =====================================

        for (int i = 0; i < 24; i++)
        {
            float localAngle =
                angle +
                (
                    i *
                    sgl::TWO_PI /
                    24.0f
                );

            // =================================
            // Orbit Position
            // =================================

            float orbitRadius =
                180.0f;

            float orbitX =
                std::cos(localAngle)
                * orbitRadius;

            float orbitY =
                std::sin(localAngle)
                * orbitRadius;

            // =================================
            // Transform
            // =================================

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        640 + orbitX,
                        360 + orbitY
                    ),

                    -localAngle * 2.0f,

                    sgl::Vec2(
                        1.0f,
                        1.0f
                    )
                );

            // =================================
            // Animated Rectangle
            // =================================

            sgl::drawRect(
                sgl::Vec2(
                    -40,
                    -15
                ),

                sgl::Vec2(
                    80,
                    30
                ),

                sgl::Color(
                    255,
                    120,
                    180
                ),

                true,

                transform
            );

            // =================================
            // Inner Triangle
            // =================================

            sgl::drawTriangle(
                sgl::Vec2(
                    0,
                    -25
                ),

                sgl::Vec2(
                    20,
                    15
                ),

                sgl::Vec2(
                    -20,
                    15
                ),

                sgl::Color(
                    120,
                    220,
                    255
                ),

                true,

                transform
            );

            // =================================
            // Orbit Circle
            // =================================

            sgl::drawCircle(
                sgl::Vec2(
                    0,
                    0
                ),

                10.0f,

                sgl::Color(
                    255,
                    255,
                    255
                ),

                true,

                transform
            );
        }

        // =====================================
        // Central Rotating Polygon
        // =====================================

        {
            sgl::Vec2 polygon[8];

            for (int i = 0; i < 8; i++)
            {
                float a =
                    (
                        i *
                        sgl::TWO_PI /
                        8.0f
                    );

                float r =
                    120.0f +
                    std::sin(
                        angle * 3.0f +
                        a * 4.0f
                    ) * 30.0f;

                polygon[i] =
                    sgl::Vec2(
                        std::cos(a) * r,
                        std::sin(a) * r
                    );
            }

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        640,
                        360
                    ),

                    angle * 0.5f,

                    sgl::Vec2(
                        1.0f,
                        1.0f
                    )
                );

            sgl::drawPolygon(
                polygon,
                8,

                sgl::Color(
                    80,
                    255,
                    180
                ),

                true,

                transform
            );
        }

        // =====================================
        // Rotating Outline Rings
        // =====================================

        for (int i = 0; i < 6; i++)
        {
            float radius =
                80.0f +
                i * 40.0f;

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        640,
                        360
                    ),

                    -angle *
                    (0.2f + i * 0.1f),

                    sgl::Vec2(
                        1.0f,
                        1.0f
                    )
                );

            sgl::drawCircle(
                sgl::Vec2(
                    0,
                    0
                ),

                radius,

                sgl::Color(
                    255,
                    255,
                    255
                ),

                false,

                transform
            );
        }

        // =====================================
        // Present
        // =====================================

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}