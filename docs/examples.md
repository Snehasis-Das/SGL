# Examples

This page contains small examples demonstrating common SGL functionality.

---

# Hello Window

```cpp
#include <sgl/core/graphics.h>

int main()
{
    sgl::createWindow(
        800,
        600,
        "Hello"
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
}
```

---

# Keyboard Input

```cpp
#include <sgl/input/keyboard.h>

if(
    sgl::isKeyPressed(
        sgl::Key::SPACE
    )
)
{
}
```

---

# Mouse Input

```cpp
#include <sgl/input/mouse.h>

if(
    sgl::isMousePressed(
        sgl::MouseButton::LEFT
    )
)
{
}
```

---

# Drawing Shapes

```cpp
#include <sgl/2d/shapes.h>

sgl::drawCircle(
    {200,200},
    50,
    sgl::Color(
        255,
        0,
        0
    )
);
```

---

# Drawing Sprites

```cpp
#include <sgl/2d/sprite.h>
#include <sgl/2d/shapes.h>

sgl::Sprite player(
    "player.png"
);

sgl::drawRect(
    {100,100},
    {64,64},
    player
);
```

---

# Transformations

```cpp
#include <sgl/2d/transform.h>

sgl::Mat3 transform =
    sgl::makeTRS(
        {200,200},
        sgl::radians(45.0f),
        {2,2}
    );
```

---

# Text Rendering

```cpp
#include <sgl/2d/text.h>

sgl::BitmapFont font(
    "font.png",
    8,
    8,
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
);

sgl::drawText(
    "HELLO",
    {100,100},
    font
);
```

---

# Playing Audio

```cpp
#include <sgl/audio/sound.h>

sgl::SoundBuffer buffer(
    "sound.wav"
);

sgl::Sound sound(
    buffer
);

sound.play();
```

---

# Procedural Audio

```cpp
std::vector<uint8_t> samples;

sgl::SoundBuffer buffer;

buffer.create(
    samples,
    44100,
    1,
    16
);
```
