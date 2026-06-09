# Input Module

The Input module provides keyboard and mouse state queries.

Keyboard and mouse functionality are provided through separate headers.

Keyboard:

```cpp
#include <sgl/input/keyboard.h>
```

Mouse:

```cpp
#include <sgl/input/mouse.h>
```

---

# Overview

The Input module allows applications to:

* Detect keyboard input
* Detect mouse input
* Query mouse position
* Detect key presses and releases
* Detect mouse button presses and releases

Input state is updated when:

```cpp
sgl::processEvents();
```

is called.

For this reason, applications should call `processEvents()` once per frame.

---

# Keyboard

Include:

```cpp
#include <sgl/input/keyboard.h>
```

---

## Key

```cpp
enum class Key
```

Represents a keyboard key.

### Alphabet Keys

```cpp
Key::A
Key::B
Key::C
...
Key::Z
```

### Special Keys

```cpp
Key::SPACE
Key::ESCAPE

Key::LEFT
Key::UP
Key::RIGHT
Key::DOWN
```

---

## isKeyDown

```cpp
bool isKeyDown(
    Key key
);
```

Returns whether a key is currently being held down.

Example:

```cpp
if(
    sgl::isKeyDown(
        sgl::Key::W
    )
)
{
}
```

---

## isKeyPressed

```cpp
bool isKeyPressed(
    Key key
);
```

Returns `true` only during the frame a key transitions from released to pressed.

Example:

```cpp
if(
    sgl::isKeyPressed(
        sgl::Key::SPACE
    )
)
{
}
```

---

## isKeyReleased

```cpp
bool isKeyReleased(
    Key key
);
```

Returns `true` only during the frame a key transitions from pressed to released.

Example:

```cpp
if(
    sgl::isKeyReleased(
        sgl::Key::ESCAPE
    )
)
{
}
```

---

# Mouse

Include:

```cpp
#include <sgl/input/mouse.h>
```

---

## MouseButton

```cpp
enum class MouseButton
{
    LEFT,
    RIGHT,
    MIDDLE
};
```

Represents a mouse button.

---

## mouseX

```cpp
int mouseX();
```

Returns the current mouse cursor x-coordinate relative to the window.

Example:

```cpp
int x =
    sgl::mouseX();
```

---

## mouseY

```cpp
int mouseY();
```

Returns the current mouse cursor y-coordinate relative to the window.

Example:

```cpp
int y =
    sgl::mouseY();
```

---

## isMouseDown

```cpp
bool isMouseDown(
    MouseButton button
);
```

Returns whether a mouse button is currently being held down.

Example:

```cpp
if(
    sgl::isMouseDown(
        sgl::MouseButton::LEFT
    )
)
{
}
```

---

## isMousePressed

```cpp
bool isMousePressed(
    MouseButton button
);
```

Returns `true` only during the frame a mouse button transitions from released to pressed.

Example:

```cpp
if(
    sgl::isMousePressed(
        sgl::MouseButton::LEFT
    )
)
{
}
```

---

## isMouseReleased

```cpp
bool isMouseReleased(
    MouseButton button
);
```

Returns `true` only during the frame a mouse button transitions from pressed to released.

Example:

```cpp
if(
    sgl::isMouseReleased(
        sgl::MouseButton::LEFT
    )
)
{
}
```

---

# Example

```cpp
#include <sgl/core/graphics.h>
#include <sgl/input/keyboard.h>
#include <sgl/input/mouse.h>

int main()
{
    sgl::createWindow(
        800,
        600,
        "Input Example"
    );

    while(sgl::running())
    {
        sgl::processEvents();

        if(
            sgl::isKeyPressed(
                sgl::Key::SPACE
            )
        )
        {
        }

        if(
            sgl::isMousePressed(
                sgl::MouseButton::LEFT
            )
        )
        {
            int x =
                sgl::mouseX();

            int y =
                sgl::mouseY();
        }

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}
```

---

# Common Usage Patterns

## Continuous Movement

```cpp
if(
    sgl::isKeyDown(
        sgl::Key::W
    )
)
{
    player.y -= speed;
}
```

Use `isKeyDown()` when an action should continue while a key is held.

---

## Single Actions

```cpp
if(
    sgl::isKeyPressed(
        sgl::Key::SPACE
    )
)
{
    fireProjectile();
}
```

Use `isKeyPressed()` when an action should occur only once per key press.

---

## Mouse Click Detection

```cpp
if(
    sgl::isMousePressed(
        sgl::MouseButton::LEFT
    )
)
{
    handleClick(
        sgl::mouseX(),
        sgl::mouseY()
    );
}
```

Use `isMousePressed()` to detect individual clicks.

```
```
