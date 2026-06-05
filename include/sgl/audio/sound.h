#pragma once

#include <sgl/audio/sound_buffer.h>

namespace sgl
{
    class SoundBuffer;

    class Sound
    {
    public:

        Sound();

        explicit Sound(
            SoundBuffer& buffer
        );

        ~Sound();

        void setBuffer(
            SoundBuffer& buffer
        );

        void play();

        void stop();

        void pause();

        void resume();

        void setLooping(
            bool looping
        );

        void setVolume(
            float volume
        );

        float getVolume() const;

        void setPitch(
            float pitch
        );

        float getPitch() const;

        bool isLooping() const;

        bool isPaused() const;

    private:

        struct Impl;
        Impl* m_impl;

        SoundBuffer*
            m_buffer;

        bool m_looping;

        float m_volume;
        float m_pitch;

        enum class State
        {
            Stopped,
            Playing,
            Paused
        };

        State m_state;
    };
}