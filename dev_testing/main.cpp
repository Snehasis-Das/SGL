#include <sgl/core/graphics.h>
#include <sgl/input/keyboard.h>

#include <sgl/2d/shapes.h>
#include <sgl/2d/sprite.h>
#include <sgl/2d/transform.h>

int main()
{
    // =====================================
    // Window
    // =====================================

    sgl::createWindow(
        1280,
        720,
        "SGL Movement Test"
    );

    // =====================================
    // Load Sprite
    // =====================================

    sgl::Sprite slime(
        "C:/Users/sneha/Desktop/MyDocuments/Pictures/slime.png"
    );

    if (!slime.isValid())
    {
        return -1;
    }

    // =====================================
    // Player State
    // =====================================

    sgl::Vec2 playerPos(
        640,
        360
    );

    float speed = 4.0f;

    // =====================================
    // Main Loop
    // =====================================

    while (sgl::running())
    {
        sgl::processEvents();

        // =================================
        // Movement
        // =================================

        if (
            sgl::isKeyDown(
                sgl::Key::W
            )
        )
        {
            playerPos.y -= speed;
        }

        if (
            sgl::isKeyDown(
                sgl::Key::S
            )
        )
        {
            playerPos.y += speed;
        }

        if (
            sgl::isKeyDown(
                sgl::Key::A
            )
        )
        {
            playerPos.x -= speed;
        }

        if (
            sgl::isKeyDown(
                sgl::Key::D
            )
        )
        {
            playerPos.x += speed;
        }

        // =================================
        // Clear
        // =================================

        sgl::clear(
            sgl::Color(
                20,
                20,
                30
            )
        );

        // =================================
        // Draw Player
        // =================================

        sgl::Mat3 transform =
            sgl::makeTranslation(
                playerPos
            );

        sgl::drawRect(
            sgl::Vec2(
                -48,
                -48
            ),

            sgl::Vec2(
                96,
                96
            ),

            slime,

            transform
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