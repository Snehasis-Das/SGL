# SGL

SGL (Simple Graphics Library) is a lightweight multimedia library written in C++.

The library provides graphics, input, mathematics, and audio functionality through a straightforward API while still exposing underlying data structures for users who need more control.

---

# Current Modules

## Core

* Window creation
* Framebuffer access
* Timing utilities
* Pixel operations

## Math

* Vec2, Vec3, Vec4
* Mat3, Mat4
* Mathematical utilities

## Input

* Keyboard input
* Mouse input

## 2D Graphics

* Shape rendering
* Sprite rendering
* Bitmap text rendering
* Transform utilities

## Audio

* WAV playback
* Procedural audio generation
* Volume and pitch control
* Direct sample access

---

# Example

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

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}
```

---

# Documentation

Detailed documentation can be found in the `docs` directory.

* getting_started.md
* core.md
* math.md
* input.md
* 2d.md
* audio.md
* examples.md
* roadmap.md

---

# Design Goals

* Simple APIs
* Minimal dependencies
* Educational implementation
* Direct data access
* Easy extensibility

---

# Status

Current release includes:

* Core
* Math
* Input
* 2D Graphics
* Audio

See `docs/roadmap.md` for future development plans.
