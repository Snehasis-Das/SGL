#include "internal.h"

namespace sgl
{
    InputState g_input = {};

    bool isKeyDown(int key)
    {
        return g_input.keys[key];
    }

    bool isKeyPressed(int key)
    {
        return
            g_input.keys[key] &&
            !g_input.previousKeys[key];
    }

    bool isKeyReleased(int key)
    {
        return
            !g_input.keys[key] &&
            g_input.previousKeys[key];
    }

    int mouseX()
    {
        return g_input.mouseX;
    }

    int mouseY()
    {
        return g_input.mouseY;
    }

    bool isMouseDown(int button)
    {
        return g_input.mouseButtons[button];
    }

    bool isMousePressed(int button)
    {
        return
            g_input.mouseButtons[button] &&
            !g_input.previousMouseButtons[button];
    }

    bool isMouseReleased(int button)
    {
        return
            !g_input.mouseButtons[button] &&
            g_input.previousMouseButtons[button];
    }
}