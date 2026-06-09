#include "internal.h"
#include <sgl/input/keyboard.h>
#include <sgl/input/mouse.h>

namespace sgl
{
    InputState g_input = {};

    // =====================================
    // Keyboard
    // =====================================

    bool isKeyDown(Key key)
    {
        return
            g_input.keys[
                static_cast<int>(key)
            ];
    }

    bool isKeyPressed(Key key)
    {
        return
            g_input.keys[
                static_cast<int>(key)
            ]
            &&
            !g_input.previousKeys[
                static_cast<int>(key)
            ];
    }

    bool isKeyReleased(Key key)
    {
        return
            !g_input.keys[
                static_cast<int>(key)
            ]
            &&
            g_input.previousKeys[
                static_cast<int>(key)
            ];
    }

    // =====================================
    // Mouse Position
    // =====================================

    int mouseX()
    {
        return g_input.mouseX;
    }

    int mouseY()
    {
        return g_input.mouseY;
    }

    // =====================================
    // Mouse Buttons
    // =====================================

    bool isMouseDown(
        MouseButton button
    )
    {
        return
            g_input.mouseButtons[
                static_cast<int>(button)
            ];
    }

    bool isMousePressed(
        MouseButton button
    )
    {
        return
            g_input.mouseButtons[
                static_cast<int>(button)
            ]
            &&
            !g_input.previousMouseButtons[
                static_cast<int>(button)
            ];
    }

    bool isMouseReleased(
        MouseButton button
    )
    {
        return
            !g_input.mouseButtons[
                static_cast<int>(button)
            ]
            &&
            g_input.previousMouseButtons[
                static_cast<int>(button)
            ];
    }
}