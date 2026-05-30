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
    float getTime();

    bool inBounds(
        int x,
        int y
    );

    void clear(const Color& color);

    void setPixel(
        int x,
        int y,
        const Color& color
    );

    void setPixelUnsafe(
        int x,
        int y,
        const Color& color
    );

    Color getPixel(
        int x,
        int y
    );

    void present();
}