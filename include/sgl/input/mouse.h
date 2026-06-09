#pragma once

namespace sgl
{
    enum class MouseButton
    {
        LEFT = 0,
        RIGHT,
        MIDDLE
    };

    int mouseX();

    int mouseY();

    bool isMouseDown(MouseButton button);

    bool isMousePressed(MouseButton button);

    bool isMouseReleased(MouseButton button);
}