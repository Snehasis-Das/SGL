#pragma once

#include "color.h"

namespace sgl
{
    bool createWindow(
        int width,
        int height,
        const char* title
    );

    void destroyWindow();

    void processEvents();

    bool running();
    int getWidth();
    int getHeight();

    bool inBounds(
        int x,
        int y
    );

    void clear(const Color& color);

    void drawPixel(
        int x,
        int y,
        const Color& color
    );

    void setPixelUnsafe(
        int x,
        int y,
        const Color& color
    );

    void drawHorizontalLineUnsafe(
        int x1,
        int x2,
        int y,
        const Color& color
    );

    void present();
}