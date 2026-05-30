#include <sgl/core/graphics.h>

#include <sgl/2d/shapes.h>
#include <sgl/2d/text.h>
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
        "SGL Bitmap Font Test"
    );

    // =====================================
    // Character Map
    // MUST match atlas order exactly
    // =====================================

    std::string characterMap =
        " !\"#$%&'()*+,-./"
        "0123456789:;<=>?"
        "@ABCDEFGHIJKLMNO"
        "PQRSTUVWXYZ[\\]^_"
        "`abcdefghijklmno"
        "pqrstuvwxyz{|}~";

    // =====================================
    // Load Font
    // =====================================

    sgl::BitmapFont font(
        "C:/Users/sneha/Desktop/MyDocuments/Pictures/font_atlas.png",
        20,
        20,
        characterMap
    );

    if (!font.isValid())
    {
        return -1;
    }

    // =====================================
    // Main Loop
    // =====================================

    while (sgl::running())
    {
        sgl::processEvents();

        float time =
            sgl::getTime();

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
                    35,
                    35,
                    45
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
                    35,
                    35,
                    45
                )
            );
        }

        // =================================
        // Normal Text
        // =================================

        sgl::drawText(
            "Simple Graphics Library",

            sgl::Vec2(
                80,
                80
            ),

            font
        );

        sgl::drawText(
            "Bitmap Font Rendering",

            sgl::Vec2(
                80,
                130
            ),

            font
        );

        // =================================
        // Multiline
        // =================================

        sgl::drawText(
            "Sprites\n"
            "Transforms\n"
            "Alpha Blending\n"
            "Text Rendering",

            sgl::Vec2(
                80,
                230
            ),

            font
        );

        // =================================
        // Rotating Text
        // =================================

        sgl::Mat3 rotateTransform =
            sgl::makeTRS(
                sgl::Vec2(
                    700,
                    450
                ),

                time,

                sgl::Vec2(
                    2.0f,
                    2.0f
                )
            );

        sgl::drawText(
            "ROTATING TEXT",

            sgl::Vec2(
                -140,
                -10
            ),

            font,

            rotateTransform
        );

        // =================================
        // Orbiting Labels
        // =================================

        for (int i = 0; i < 8; i++)
        {
            float angle =
                time
                +
                i * 0.8f;

            float px =
                700
                +
                std::cos(angle)
                * 250.0f;

            float py =
                450
                +
                std::sin(angle)
                * 250.0f;

            sgl::Mat3 orbitTransform =
                sgl::makeTRS(
                    sgl::Vec2(
                        px,
                        py
                    ),

                    angle,

                    sgl::Vec2(
                        1.0f,
                        1.0f
                    )
                );

            sgl::drawText(
                "SGL",

                sgl::Vec2(
                    -30,
                    -10
                ),

                font,

                orbitTransform
            );
        }

        // =================================
        // Pulsing Text
        // =================================

        float scale =
            1.5f
            +
            std::sin(
                time * 3.0f
            ) * 0.5f;

        sgl::Mat3 pulseTransform =
            sgl::makeTRS(
                sgl::Vec2(
                    980,
                    700
                ),

                std::sin(
                    time
                ) * 0.2f,

                sgl::Vec2(
                    scale,
                    scale
                )
            );

        sgl::drawText(
            "HELLO WORLD",

            sgl::Vec2(
                -120,
                -10
            ),

            font,

            pulseTransform
        );

        // =================================
        // Debug Console
        // =================================

        sgl::drawRect(
            sgl::Vec2(
                40,
                720
            ),

            sgl::Vec2(
                520,
                130
            ),

            sgl::Color(
                0,
                0,
                0,
                180
            ),

            true
        );

        sgl::drawText(
            "> Renderer Online\n"
            "> Font Loaded\n"
            "> UV Mapping Active\n"
            "> SGL Ready",

            sgl::Vec2(
                60,
                750
            ),

            font
        );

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