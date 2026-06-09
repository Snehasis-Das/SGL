# Getting Started

This guide will help you create and run your first SGL application.

---

# Prerequisites

Before using SGL, ensure that:

* A C++ compiler is installed
* The SGL source code is available in your project
* The required source files are included in your build

---

# Creating a Window

Include the graphics header:

```cpp
#include <sgl/core/graphics.h>
```

Create a window:

```cpp
sgl::createWindow(
    800,
    600,
    "My First SGL App"
);
```

---

# The Main Loop

Most SGL applications follow the same structure:

```cpp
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
```

---

# Drawing Something

Include:

```cpp
#include <sgl/2d/shapes.h>
```

Draw a rectangle:

```cpp
sgl::drawRect(
    {100,100},
    {200,100},
    sgl::Color(
        255,
        0,
        0
    )
);
```

---

# Handling Input

Include:

```cpp
#include <sgl/input/keyboard.h>
```

Check if a key is pressed:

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

# Playing Audio

Include:

```cpp
#include <sgl/audio/sound.h>
```

Load and play a sound:

```cpp
sgl::SoundBuffer buffer;

buffer.loadFromFile(
    "sound.wav"
);

sgl::Sound sound(
    buffer
);

sound.play();
```

---

# Complete Example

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
                40,
                40,
                40
            )
        );

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}
```

---

# Next Steps

After creating your first application:

* Read `core.md`
* Read `math.md`
* Read `input.md`
* Read `2d.md`
* Read `audio.md`

Each document covers a specific module in detail.
