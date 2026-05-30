#include <sgl/core/graphics.h>
#include <sgl/input/keyboard.h>
#include <sgl/2d/shapes.h>
#include <sgl/2d/sprite.h>
#include <sgl/2d/text.h>
#include <sgl/2d/transform.h>

#include <cmath>

int main()
{
    // =====================================
    // Window
    // =====================================

    sgl::createWindow(
        1600,
        900,
        "SGL Game UI Demo"
    );

    // =====================================
    // Character Map
    // Must match your font atlas
    // =====================================

    std::string characterMap =
        " !\"#$%&'()*+,-./"
        "0123456789:;<=>?"
        "@ABCDEFGHIJKLMNO"
        "PQRSTUVWXYZ[\\]^_"
        "`abcdefghijklmno"
        "pqrstuvwxyz{|}~";

    // =====================================
    // Assets
    // =====================================

    sgl::Sprite background(
        "C:/Users/sneha/Downloads/background.jpeg"
    );

    sgl::Sprite logo(
        "C:/Users/sneha/Downloads/game_logo.png"
    );

    sgl::Sprite particle(
        "C:/Users/sneha/Downloads/particle.png"
    );

    sgl::BitmapFont font(
        "C:/Users/sneha/Desktop/MyDocuments/Pictures/font_atlas.png",
        20,
        20,
        characterMap
    );

    // =====================================
    // Safety
    // =====================================

    if (
        !background.isValid()
        ||
        !logo.isValid()
        ||
        !particle.isValid()
        ||
        !font.isValid()
    )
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
        // Clear
        // =================================

        sgl::clear(
            sgl::Color(
                15,
                18,
                28
            )
        );

        // =================================
        // Background
        // =================================

        sgl::drawRect(
            sgl::Vec2(
                0,
                0
            ),

            sgl::Vec2(
                1600,
                900
            ),

            background
        );

        // =================================
        // Floating Particles
        // =================================

        for (int i = 0; i < 25; i++)
        {
            float angle =
                time * 0.2f
                +
                i * 0.5f;

            float px =
                800
                +
                std::cos(angle)
                * (300 + i * 8);

            float py =
                450
                +
                std::sin(angle * 1.4f)
                * (180 + i * 5);

            float scale =
                0.5f
                +
                std::sin(
                    time * 2.0f
                    +
                    i
                ) * 0.2f;

            sgl::Mat3 particleTransform =
                sgl::makeTRS(
                    sgl::Vec2(
                        px,
                        py
                    ),

                    angle,

                    sgl::Vec2(
                        scale,
                        scale
                    )
                );

            sgl::drawRect(
                sgl::Vec2(
                    -16,
                    -16
                ),

                sgl::Vec2(
                    32,
                    32
                ),

                particle,

                particleTransform
            );
        }

        // =================================
        // Glassmorphism Panel
        // =================================

        float pulse =
            1.0f
            +
            std::sin(
                time * 2.0f
            ) * 0.015f;

        sgl::Mat3 panelTransform =
            sgl::makeTRS(
                sgl::Vec2(
                    800,
                    450
                ),

                std::sin(
                    time * 0.5f
                ) * 0.01f,

                sgl::Vec2(
                    pulse,
                    pulse
                )
            );

        // Main translucent panel

        sgl::drawRect(
            sgl::Vec2(
                -260,
                -220
            ),

            sgl::Vec2(
                520,
                440
            ),

            sgl::Color(
                255,
                255,
                255,
                55
            ),

            true,

            panelTransform
        );

        // Border glow

        sgl::drawRect(
            sgl::Vec2(
                -260,
                -220
            ),

            sgl::Vec2(
                520,
                440
            ),

            sgl::Color(
                255,
                255,
                255,
                120
            ),

            false,

            panelTransform
        );

        // =================================
        // Logo Animation
        // =================================

        float logoScale =
            1.0f
            +
            std::sin(
                time * 3.0f
            ) * 0.05f;

        sgl::Mat3 logoTransform =
            sgl::makeTRS(
                sgl::Vec2(
                    800,
                    250
                ),

                std::sin(
                    time
                ) * 0.04f,

                sgl::Vec2(
                    logoScale,
                    logoScale
                )
            );

        sgl::drawRect(
            sgl::Vec2(
                -120,
                -120
            ),

            sgl::Vec2(
                240,
                240
            ),

            logo,

            logoTransform
        );

        // =================================
        // Menu Text
        // =================================

        sgl::drawText(
            "SIMPLE GRAPHICS LIBRARY",

            sgl::Vec2(
                520,
                390
            ),

            font
        );

        // =================================
        // Animated Selection
        // =================================

        float selectorX =
            560
            +
            std::sin(
                time * 6.0f
            ) * 8.0f;

        sgl::drawText(
            "> START GAME",

            sgl::Vec2(
                selectorX,
                470
            ),

            font
        );

        sgl::drawText(
            "  SETTINGS",

            sgl::Vec2(
                560,
                520
            ),

            font
        );

        sgl::drawText(
            "  CREDITS",

            sgl::Vec2(
                560,
                570
            ),

            font
        );

        sgl::drawText(
            "  EXIT",

            sgl::Vec2(
                560,
                620
            ),

            font
        );

        // =================================
        // Footer
        // =================================

        sgl::drawText(
            "POWERED BY SGL",

            sgl::Vec2(
                620,
                780
            ),

            font
        );

        // =================================
        // Corner Decorations
        // =================================

        for (int i = 0; i < 4; i++)
        {
            float rotation =
                time
                +
                i;

            float x =
                (i % 2 == 0)
                ? 120.0f
                : 1480.0f;

            float y =
                (i < 2)
                ? 120.0f
                : 780.0f;

            sgl::Mat3 decoTransform =
                sgl::makeTRS(
                    sgl::Vec2(
                        x,
                        y
                    ),

                    rotation,

                    sgl::Vec2(
                        1.5f,
                        1.5f
                    )
                );

            sgl::drawRect(
                sgl::Vec2(
                    -20,
                    -20
                ),

                sgl::Vec2(
                    40,
                    40
                ),

                particle,

                decoTransform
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