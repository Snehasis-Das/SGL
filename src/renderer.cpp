#include "internal.h"

#include <windows.h>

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
}