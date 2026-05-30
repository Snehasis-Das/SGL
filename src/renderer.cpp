#include "internal.h"

#include <windows.h>
#include <sgl/core/color.h>

namespace sgl
{
    RendererState g_renderer = {};

    uint32_t packColor(
        uint8_t r,
        uint8_t g,
        uint8_t b,
        uint8_t a
    )
    {
        return
            ((uint32_t)a << 24) |
            ((uint32_t)r << 16) |
            ((uint32_t)g << 8)  |
            ((uint32_t)b);
    }

    Color unpackColor(
        uint32_t packed
    )
    {
        Color color;

        color.a =
            (packed >> 24) & 0xFF;

        color.r =
            (packed >> 16) & 0xFF;

        color.g =
            (packed >> 8) & 0xFF;

        color.b =
            packed & 0xFF;

        return color;
    }
}