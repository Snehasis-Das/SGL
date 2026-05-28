#include <sgl/core/graphics.h>

#include <sgl/2d/shapes.h>
#include <sgl/2d/transform.h>

#include <sgl/math/constants.h>

#include <cmath>

int main()
{
    sgl::createWindow(
        1400,
        900,
        "SGL Non-Rotation Stress Test"
    );

    float time = 0.0f;

    while (sgl::running())
    {
        sgl::processEvents();

        time += 0.01f;

        // =====================================
        // Background Gradient Stripes
        // =====================================

        sgl::clear(
            sgl::Color(
                8,
                8,
                18
            )
        );

        for (int i = 0; i < 900; i += 8)
        {
            int c =
                20 +
                (int)(
                    std::sin(
                        time +
                        i * 0.01f
                    ) * 20.0f
                );

            sgl::drawRect(
                sgl::Vec2(
                    0,
                    (float)i
                ),

                sgl::Vec2(
                    1400,
                    8
                ),

                sgl::Color(
                    c,
                    c,
                    c + 10
                )
            );
        }

        // =====================================
        // Pulsing Grid
        // =====================================

        for (int x = 0; x < 1400; x += 80)
        {
            float scaleY =
                0.5f +
                std::sin(
                    time +
                    x * 0.02f
                ) * 0.5f;

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        (float)x,
                        450
                    ),

                    0.0f,

                    sgl::Vec2(
                        1.0f,
                        scaleY + 1.5f
                    )
                );

            sgl::drawRect(
                sgl::Vec2(
                    -2,
                    -300
                ),

                sgl::Vec2(
                    4,
                    600
                ),

                sgl::Color(
                    40,
                    80,
                    255
                ),

                true,

                transform
            );
        }

        for (int y = 0; y < 900; y += 80)
        {
            float scaleX =
                0.5f +
                std::sin(
                    time +
                    y * 0.02f
                ) * 0.5f;

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        700,
                        (float)y
                    ),

                    0.0f,

                    sgl::Vec2(
                        scaleX + 1.5f,
                        1.0f
                    )
                );

            sgl::drawRect(
                sgl::Vec2(
                    -500,
                    -2
                ),

                sgl::Vec2(
                    1000,
                    4
                ),

                sgl::Color(
                    255,
                    60,
                    60
                ),

                true,

                transform
            );
        }

        // =====================================
        // Moving Triangle Waves
        // =====================================

        for (int i = 0; i < 24; i++)
        {
            float x =
                100.0f +
                i * 50.0f;

            float y =
                450.0f +
                std::sin(
                    time * 2.0f +
                    i * 0.3f
                ) * 180.0f;

            float scale =
                0.8f +
                std::sin(
                    time * 3.0f +
                    i
                ) * 0.4f;

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(x, y),

                    0.0f,

                    sgl::Vec2(
                        scale,
                        scale
                    )
                );

            sgl::drawTriangle(
                sgl::Vec2(
                    0,
                    -30
                ),

                sgl::Vec2(
                    25,
                    20
                ),

                sgl::Vec2(
                    -25,
                    20
                ),

                sgl::Color(
                    255,
                    220,
                    80
                ),

                true,

                transform
            );
        }

        // =====================================
        // Scaling Circle Tunnel
        // =====================================

        for (int i = 0; i < 18; i++)
        {
            float scale =
                0.5f +
                i * 0.15f +
                std::sin(
                    time * 2.0f +
                    i
                ) * 0.08f;

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        700,
                        450
                    ),

                    0.0f,

                    sgl::Vec2(
                        scale,
                        scale
                    )
                );

            sgl::drawCircle(
                sgl::Vec2(
                    0,
                    0
                ),

                60,

                sgl::Color(
                    120,
                    255,
                    180
                ),

                false,

                transform
            );
        }

        // =====================================
        // Polygon Pulse Field
        // =====================================

        for (int i = 0; i < 10; i++)
        {
            sgl::Vec2 poly[6];

            for (int j = 0; j < 6; j++)
            {
                float a =
                    j *
                    sgl::TWO_PI /
                    6.0f;

                float r =
                    40.0f +
                    std::sin(
                        time * 4.0f +
                        i +
                        j
                    ) * 12.0f;

                poly[j] =
                    sgl::Vec2(
                        std::cos(a) * r,
                        std::sin(a) * r
                    );
            }

            float px =
                150.0f +
                i * 120.0f;

            float py =
                150.0f +
                std::sin(
                    time +
                    i
                ) * 40.0f;

            float scale =
                1.0f +
                std::sin(
                    time * 2.0f +
                    i
                ) * 0.3f;

            sgl::Mat3 transform =
                sgl::makeTRS(
                    sgl::Vec2(
                        px,
                        py
                    ),

                    0.0f,

                    sgl::Vec2(
                        scale,
                        scale
                    )
                );

            sgl::drawPolygon(
                poly,
                6,

                sgl::Color(
                    255,
                    100,
                    220
                ),

                true,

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