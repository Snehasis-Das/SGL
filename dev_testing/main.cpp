#include <sgl/core/graphics.h>

#include <sgl/2d/shapes.h>
#include <sgl/2d/sprite.h>
#include <sgl/2d/transform.h>

#include <cmath>

int main()
{
    // =====================================
    // Window
    // =====================================

    sgl::createWindow(
        1400,
        900,
        "SGL Alpha Blending Test"
    );

    // =====================================
    // Texture
    // =====================================

    sgl::Sprite battleground(
        "C:/Users/sneha/Desktop/MyDocuments/Pictures/battleground_uv.png"
    );

    if (!battleground.isValid())
    {
        return -1;
    }

    // =====================================
    // Animation
    // =====================================

    float time = 0.0f;

    // =====================================
    // Main Loop
    // =====================================

    while (sgl::running())
    {
        sgl::processEvents();

        time += 0.01f;

        // =================================
        // Background
        // =================================

        sgl::clear(
            sgl::Color(
                20,
                22,
                28
            )
        );

        // =================================
        // Grid
        // =================================

        for (int x = 0; x < 1400; x += 50)
        {
            sgl::drawLine(
                sgl::Vec2(
                    (float)x,
                    0
                ),

                sgl::Vec2(
                    (float)x,
                    900
                ),

                sgl::Color(
                    40,
                    40,
                    50
                )
            );
        }

        for (int y = 0; y < 900; y += 50)
        {
            sgl::drawLine(
                sgl::Vec2(
                    0,
                    (float)y
                ),

                sgl::Vec2(
                    1400,
                    (float)y
                ),

                sgl::Color(
                    40,
                    40,
                    50
                )
            );
        }

        // =================================
        // Opaque Background Texture
        // =================================

        sgl::Mat3 bgTransform =
            sgl::makeTRS(
                sgl::Vec2(
                    220,
                    120
                ),

                0.0f,

                sgl::Vec2(
                    1.0f,
                    1.0f
                )
            );

        sgl::drawRect(
            sgl::Vec2(
                0,
                0
            ),

            sgl::Vec2(
                512,
                512
            ),

            battleground,

            bgTransform
        );

        // =================================
        // Semi Transparent Red Overlay
        // =================================

        sgl::drawRect(
            sgl::Vec2(
                300,
                180
            ),

            sgl::Vec2(
                350,
                220
            ),

            sgl::Color(
                255,
                60,
                60,
                120
            ),

            true
        );

        // =================================
        // Semi Transparent Blue Overlay
        // =================================

        sgl::drawCircle(
            sgl::Vec2(
                620,
                420
            ),

            140,

            sgl::Color(
                80,
                120,
                255,
                120
            ),

            true
        );

        // =================================
        // Pulsing Transparent Triangle
        // =================================

        float pulseAlpha =
            (
                std::sin(
                    time * 3.0f
                ) * 0.5f
                +
                0.5f
            ) * 255.0f;

        sgl::Mat3 triTransform =
            sgl::makeTRS(
                sgl::Vec2(
                    1000,
                    300
                ),

                time,

                sgl::Vec2(
                    1.0f,
                    1.0f
                )
            );

        sgl::drawTriangle(
            sgl::Vec2(
                -120,
                -100
            ),

            sgl::Vec2(
                120,
                -100
            ),

            sgl::Vec2(
                0,
                140
            ),

            sgl::Color(
                255,
                220,
                80,
                (uint8_t)pulseAlpha
            ),

            true,

            triTransform
        );

        // =================================
        // Transparent Textured Rectangle
        // =================================

        float texAlpha =
            (
                std::sin(
                    time * 2.0f
                ) * 0.5f
                +
                0.5f
            ) * 255.0f;

        sgl::drawRect(
            sgl::Vec2(
                820,
                520
            ),

            sgl::Vec2(
                350,
                220
            ),

            battleground,

            sgl::makeTRS(
                sgl::Vec2(
                    0,
                    0
                ),

                time * 0.3f,

                sgl::Vec2(
                    1.0f,
                    1.0f
                )
            )
        );

        // =================================
        // Alpha Blended White Fog
        // =================================

        for (int i = 0; i < 12; i++)
        {
            float x =
                120.0f +
                i * 100.0f;

            float y =
                700.0f +
                std::sin(
                    time * 2.0f
                    +
                    i
                ) * 30.0f;

            sgl::drawCircle(
                sgl::Vec2(
                    x,
                    y
                ),

                70,

                sgl::Color(
                    255,
                    255,
                    255,
                    40
                ),

                true
            );
        }

        // =================================
        // Present
        // =================================

        sgl::present();
    }

    // =====================================
    // Cleanup
    // =====================================

    sgl::destroyWindow();

    return 0;
}