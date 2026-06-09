# Audio Module

The Audio module provides sound playback and audio data management.

All audio functionality is available through a single header:

```cpp
#include <sgl/audio/sound.h>
```

---

# Overview

The Audio module consists of two classes:

* `SoundBuffer` - Stores audio sample data
* `Sound` - Plays audio using a SoundBuffer

Typical usage:

```cpp
sgl::SoundBuffer buffer;

buffer.loadFromFile(
    "gunshot.wav"
);

sgl::Sound sound(
    buffer
);

sound.play();
```

---

# Supported Formats

Currently supported:

* WAV files

The loaded audio must be compatible with the underlying audio system.

---

# SoundBuffer

```cpp
sgl::SoundBuffer
```

Stores audio samples and audio format information.

A single SoundBuffer can be shared by multiple Sound objects.

---

## Constructors

### Default Constructor

```cpp
SoundBuffer();
```

Creates an empty SoundBuffer.

---

### File Constructor

```cpp
SoundBuffer(
    const std::string& filepath
);
```

Attempts to load a sound file immediately.

Example:

```cpp
sgl::SoundBuffer buffer(
    "gunshot.wav"
);
```

---

## loadFromFile

```cpp
bool loadFromFile(
    const std::string& filepath
);
```

Loads audio data from a file.

Returns `true` on success and `false` on failure.

Example:

```cpp
if(
    !buffer.loadFromFile(
        "gunshot.wav"
    )
)
{
}
```

---

## isValid

```cpp
bool isValid() const;
```

Returns whether the SoundBuffer contains valid audio data.

Example:

```cpp
if(buffer.isValid())
{
}
```

---

## getSampleRate

```cpp
int getSampleRate() const;
```

Returns the sample rate in Hertz.

Example:

```cpp
int rate =
    buffer.getSampleRate();
```

Typical values:

```text
22050
44100
48000
```

---

## getChannelCount

```cpp
int getChannelCount() const;
```

Returns the number of audio channels.

Common values:

```text
1 = Mono
2 = Stereo
```

---

## getBitsPerSample

```cpp
int getBitsPerSample() const;
```

Returns the audio bit depth.

Common values:

```text
8
16
```

---

## getDuration

```cpp
float getDuration() const;
```

Returns the sound duration in seconds.

Example:

```cpp
float duration =
    buffer.getDuration();
```

---

## getSampleCount

```cpp
size_t getSampleCount() const;
```

Returns the total number of stored sample bytes.

Example:

```cpp
size_t count =
    buffer.getSampleCount();
```

---

## clear

```cpp
void clear();
```

Removes all audio data from the buffer.

Example:

```cpp
buffer.clear();
```

---

## Audio Sample Access

### getSamples

```cpp
const std::vector<uint8_t>&
getSamples() const;
```

Returns a read-only reference to the sample data.

---

```cpp
std::vector<uint8_t>&
getSamples();
```

Returns a modifiable reference to the sample data.

---

### getData

```cpp
uint8_t* getData();
```

Returns a pointer to the raw sample data.

---

```cpp
const uint8_t* getData() const;
```

Returns a read-only pointer to the raw sample data.

These functions allow advanced users to inspect or modify audio directly.

---

## create

```cpp
bool create(
    const std::vector<uint8_t>& samples,
    int sampleRate,
    int channelCount,
    int bitsPerSample
);
```

Creates a SoundBuffer from user-provided audio data.

Returns `true` on success and `false` on failure.

Example:

```cpp
std::vector<uint8_t> samples;

buffer.create(
    samples,
    44100,
    1,
    16
);
```

This function is useful for:

* Procedural audio
* Generated sound effects
* Audio synthesis
* Runtime audio modification

---

# Sound

```cpp
sgl::Sound
```

Represents a playable sound.

A Sound requires a valid SoundBuffer before playback.

---

## Constructors

### Default Constructor

```cpp
Sound();
```

Creates a Sound with no assigned buffer.

---

### Buffer Constructor

```cpp
Sound(
    SoundBuffer& buffer
);
```

Creates a Sound using an existing SoundBuffer.

Example:

```cpp
sgl::Sound sound(
    buffer
);
```

---

## setBuffer

```cpp
void setBuffer(
    SoundBuffer& buffer
);
```

Assigns a SoundBuffer to the Sound.

Example:

```cpp
sound.setBuffer(
    buffer
);
```

---

# Playback Control

## play

```cpp
void play();
```

Starts playback.

If the sound is already playing, playback restarts from the beginning.

Example:

```cpp
sound.play();
```

---

## stop

```cpp
void stop();
```

Stops playback.

---

## pause

```cpp
void pause();
```

Pauses playback while preserving the current position.

---

## resume

```cpp
void resume();
```

Resumes playback after pausing.

---

# Looping

## setLooping

```cpp
void setLooping(
    bool looping
);
```

Enables or disables looping.

Example:

```cpp
sound.setLooping(
    true
);
```

---

## isLooping

```cpp
bool isLooping() const;
```

Returns the current looping state.

---

# Volume

## setVolume

```cpp
void setVolume(
    float volume
);
```

Sets playback volume.

Example:

```cpp
sound.setVolume(
    0.5f
);
```

Typical values:

```text
0.0 = Silent
1.0 = Original Volume
```

Values above 1.0 may increase loudness.

---

## getVolume

```cpp
float getVolume() const;
```

Returns the current volume multiplier.

---

# Pitch

## setPitch

```cpp
void setPitch(
    float pitch
);
```

Changes playback pitch.

Example:

```cpp
sound.setPitch(
    2.0f
);
```

Typical values:

```text
0.5 = Lower Pitch
1.0 = Original Pitch
2.0 = Higher Pitch
```

---

## getPitch

```cpp
float getPitch() const;
```

Returns the current pitch multiplier.

---

# Playback State

## isPaused

```cpp
bool isPaused() const;
```

Returns whether playback is currently paused.

---

# Example

```cpp
#include <sgl/audio/sound.h>

int main()
{
    sgl::SoundBuffer buffer;

    if(
        !buffer.loadFromFile(
            "gunshot.wav"
        )
    )
    {
        return 1;
    }

    sgl::Sound sound(
        buffer
    );

    sound.setVolume(
        0.8f
    );

    sound.play();

    while(true)
    {
    }

    return 0;
}
```

---

# Procedural Audio Example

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

This allows applications to generate audio entirely at runtime without loading files.

---

# Design Notes

A SoundBuffer owns audio data.

A Sound references a SoundBuffer and controls playback.

Multiple Sound objects may reference the same SoundBuffer, allowing the same audio data to be reused without duplication.
