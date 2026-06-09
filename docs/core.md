# Core Module

The Core module provides window creation, event processing, timing, framebuffer access, and basic color utilities.

Include:

```cpp
#include <sgl/core/graphics.h>
```

---

# Overview

Most SGL applications begin by creating a window through the Core module.

The Core module is responsible for:

* Creating and destroying windows
* Processing operating system events
* Accessing window dimensions
* Timing utilities
* Framebuffer management
* Direct pixel manipulation

---

# Color

```cpp
sgl::Color
```

Represents a color using RGBA channels.

## Constructors

### Default Constructor

```cpp
Color()
```

Creates an opaque black color.

```cpp
sgl::Color color;
```

Equivalent to:

```cpp
sgl::Color(0, 0, 0, 255);
```

---

### Parameterized Constructor

```cpp
Color(
    uint8_t red,
    uint8_t green,
    uint8_t blue,
    uint8_t alpha = 255
)
```

Creates a color from RGBA values.

Example:

```cpp
sgl::Color red(255, 0, 0);

sgl::Color transparentBlue(
    0,
    0,
    255,
    128
);
```

---

# Window Functions

## createWindow

```cpp
bool createWindow(
    int width,
    int height,
    const char* title
);
```

Creates a window.

Returns `true` on success and `false` on failure.

Example:

```cpp
sgl::createWindow(
    800,
    600,
    "My Game"
);
```

---

## destroyWindow

```cpp
void destroyWindow();
```

Destroys the current window and releases associated resources.

Example:

```cpp
sgl::destroyWindow();
```

---

## processEvents

```cpp
void processEvents();
```

Processes operating system events.

This function should typically be called once every frame.

Example:

```cpp
while(sgl::running())
{
    sgl::processEvents();
}
```

---

## running

```cpp
bool running();
```

Returns whether the application should continue running.

Typically used as the condition for the main loop.

Example:

```cpp
while(sgl::running())
{
}
```

---

# Window Information

## getWidth

```cpp
int getWidth();
```

Returns the current window width in pixels.

---

## getHeight

```cpp
int getHeight();
```

Returns the current window height in pixels.

---

# Timing

## getTime

```cpp
float getTime();
```

Returns the elapsed time since application startup in seconds.

Example:

```cpp
float time =
    sgl::getTime();
```

---

# Framebuffer Operations

## clear

```cpp
void clear(
    const Color& color
);
```

Fills the framebuffer with a single color.

Example:

```cpp
sgl::clear(
    sgl::Color(
        20,
        20,
        20
    )
);
```

---

## present

```cpp
void present();
```

Displays the current framebuffer contents.

Typically called once per frame after all drawing operations have completed.

Example:

```cpp
sgl::present();
```

---

# Pixel Access

## inBounds

```cpp
bool inBounds(
    int x,
    int y
);
```

Returns whether a pixel coordinate lies inside the window.

Example:

```cpp
if(sgl::inBounds(x, y))
{
}
```

---

## setPixel

```cpp
void setPixel(
    int x,
    int y,
    const Color& color
);
```

Sets a pixel after performing bounds checking.

Example:

```cpp
sgl::setPixel(
    100,
    100,
    sgl::Color(
        255,
        0,
        0
    )
);
```

---

## setPixelUnsafe

```cpp
void setPixelUnsafe(
    int x,
    int y,
    const Color& color
);
```

Sets a pixel without performing bounds checking.

Use only when the coordinates are known to be valid.

Example:

```cpp
sgl::setPixelUnsafe(
    x,
    y,
    sgl::Color(
        255,
        255,
        255
    )
);
```

---

## getPixel

```cpp
Color getPixel(
    int x,
    int y
);
```

Returns the color stored at the specified pixel.

Example:

```cpp
sgl::Color color =
    sgl::getPixel(
        10,
        10
    );
```

---

# Minimal Example

```cpp
#include <sgl/core/graphics.h>

int main()
{
    sgl::createWindow(
        800,
        600,
        "Hello SGL"
    );

    while(sgl::running())
    {
        sgl::processEvents();

        sgl::clear(
            sgl::Color(
                30,
                30,
                30
            )
        );

        sgl::setPixel(
            400,
            300,
            sgl::Color(
                255,
                0,
                0
            )
        );

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}
```
