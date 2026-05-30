#pragma once

#include <windows.h>
#include <sgl/core/color.h>
#include <cstdint>

namespace sgl
{
    struct WindowState
    {
        HWND hwnd;
        bool running;

        int width;
        int height;
    };

    struct RendererState
    {
        BITMAPINFO bitmapInfo;

        void* memory;

        int width;
        int height;

        int pitch;
    };

    struct InputState
    {
        bool keys[256];
        bool previousKeys[256];

        bool mouseButtons[8];
        bool previousMouseButtons[8];

        int mouseX;
        int mouseY;
    };

    extern InputState g_input;
    extern WindowState g_window;
    extern RendererState g_renderer;

    uint32_t packColor(
        uint8_t r,
        uint8_t g,
        uint8_t b,
        uint8_t a
    );

    Color unpackColor(uint32_t packed);
}