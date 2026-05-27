#include <sgl/core/graphics.h>

#include <sgl/input/keyboard.h>
#include <sgl/input/keycodes.h>
#include <sgl/input/mouse.h>

int main()
{
    const int windowWidth  = 800;
    const int windowHeight = 600;

    if (!sgl::createWindow(
        windowWidth,
        windowHeight,
        "SGL Input Test"
    ))
    {
        return -1;
    }

    int rectX = 350;
    int rectY = 250;

    int rectWidth  = 100;
    int rectHeight = 100;

    int speed = 4;

    while (sgl::running())
    {
        sgl::processEvents();

        // =========================
        // Keyboard Movement
        // =========================

        if (sgl::isKeyDown(sgl::KEY_LEFT))
        {
            rectX -= speed;
        }

        if (sgl::isKeyDown(sgl::KEY_RIGHT))
        {
            rectX += speed;
        }

        if (sgl::isKeyDown(sgl::KEY_UP))
        {
            rectY -= speed;
        }

        if (sgl::isKeyDown(sgl::KEY_DOWN))
        {
            rectY += speed;
        }
 
        // =========================
        // Border Collision
        // =========================

        if (rectX < 0)
        {
            rectX = 0;
        }

        if (rectY < 0)
        {
            rectY = 0;
        }

        if (rectX + rectWidth > windowWidth)
        {
            rectX = windowWidth - rectWidth;
        }

        if (rectY + rectHeight > windowHeight)
        {
            rectY = windowHeight - rectHeight;
        }

        // =========================
        // Background Color
        // =========================

        sgl::clear(
            sgl::Color(25, 25, 35)
        );

        // =========================
        // Rectangle Color
        // =========================

        sgl::Color rectColor(
            255,
            120,
            40
        );

        // Change color when space pressed

        if (sgl::isKeyDown(sgl::KEY_SPACE))
        {
            rectColor =
                sgl::Color(50, 220, 100);
        }

        // Change color when mouse held

        if (sgl::isMouseDown(sgl::MOUSE_LEFT))
        {
            rectColor =
                sgl::Color(220, 50, 50);
        }

        // =========================
        // Draw Rectangle
        // =========================

        for (int y = 0; y < rectHeight; y++)
        {
            for (int x = 0; x < rectWidth; x++)
            {
                sgl::drawPixel(
                    rectX + x,
                    rectY + y,
                    rectColor
                );
            }
        }

        // =========================
        // Mouse Cursor Pixel
        // =========================

        int mx = sgl::mouseX();
        int my = sgl::mouseY();

        for (int y = -4; y <= 4; y++)
        {
            for (int x = -4; x <= 4; x++)
            {
                sgl::drawPixel(
                    mx + x,
                    my + y,
                    sgl::Color(255, 255, 255)
                );
            }
        }

        // =========================
        // Present Frame
        // =========================

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}