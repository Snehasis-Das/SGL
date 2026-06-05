#include "sgl/audio/sound.h"

#include "sgl/audio/sound_buffer.h"

#include "audio_device.h"

#include <xaudio2.h>

namespace sgl
{
    struct Sound::Impl
    {
        IXAudio2SourceVoice*
            voice = nullptr;
    };

    Sound::Sound()
        :
        m_impl(new Impl()),

        m_buffer(nullptr),

        m_looping(false),

        m_volume(1.0f),

        m_pitch(1.0f),

        m_state(
            State::Stopped
        )
    {
        AudioDevice::get()
            .initialize();
    }

    Sound::Sound(
        SoundBuffer& buffer
    )
        :
        Sound()
    {
        setBuffer(
            buffer
        );
    }

    Sound::~Sound()
    {
        if (
            m_impl
            &&
            m_impl->voice
        )
        {
            m_impl->voice
                ->DestroyVoice();

            m_impl->voice =
                nullptr;
        }

        delete m_impl;
    }

    void Sound::setBuffer(
        SoundBuffer& buffer
    )
    {
        m_buffer =
            &buffer;

        if (
            m_impl->voice
        )
        {
            m_impl->voice
                ->DestroyVoice();

            m_impl->voice =
                nullptr;
        }

        WAVEFORMATEX format =
        {};

        format.wFormatTag =
            WAVE_FORMAT_PCM;

        format.nChannels =
            (WORD)
            buffer.m_channelCount;

        format.nSamplesPerSec =
            (DWORD)
            buffer.m_sampleRate;

        format.wBitsPerSample =
            (WORD)
            buffer.m_bitsPerSample;

        format.nBlockAlign =
            (
                format.nChannels
                *
                format.wBitsPerSample
            ) / 8;

        format.nAvgBytesPerSec =
            format.nSamplesPerSec
            *
            format.nBlockAlign;

        HRESULT hr =
            AudioDevice::get()
            .getEngine()
            ->CreateSourceVoice(
                &m_impl->voice,
                &format
            );

        if (
            FAILED(hr)
        )
        {
            m_impl->voice =
                nullptr;
        }

        m_impl->voice->SetVolume(
            m_volume
        );

        m_impl->voice->SetFrequencyRatio(
            m_pitch
        );
    }

    void Sound::play()
    {
        if (
            !m_buffer
            ||
            !m_impl->voice
        )
        {
            return;
        }

        m_impl->voice
            ->Stop();

        m_impl->voice
            ->FlushSourceBuffers();

        XAUDIO2_BUFFER buffer =
        {};

        buffer.AudioBytes =
            (UINT32)
            m_buffer
            ->m_samples
            .size();

        buffer.pAudioData =
            m_buffer
            ->m_samples
            .data();

        buffer.Flags =
            XAUDIO2_END_OF_STREAM;

        if (
            m_looping
        )
        {
            buffer.LoopCount =
                XAUDIO2_LOOP_INFINITE;
        }

        HRESULT hr =
            m_impl->voice
            ->SubmitSourceBuffer(
                &buffer
            );

        if (
            FAILED(hr)
        )
        {
            return;
        }

        m_impl->voice
            ->Start();

        m_state =
            State::Playing;
    }

    void Sound::stop()
    {
        if (
            !m_impl->voice
        )
        {
            return;
        }

        m_impl->voice
            ->Stop();

        m_impl->voice
            ->FlushSourceBuffers();

        m_state =
            State::Stopped;
    }

    void Sound::pause()
    {
        if (
            !m_impl->voice
        )
        {
            return;
        }

        m_impl->voice
            ->Stop();

        m_state =
            State::Paused;
    }

    void Sound::resume()
    {
        if (
            !m_impl->voice
        )
        {
            return;
        }

        if (
            m_state
            !=
            State::Paused
        )
        {
            return;
        }

        m_impl->voice
            ->Start();

        m_state =
            State::Playing;
    }

    void Sound::setLooping(
        bool looping
    )
    {
        m_looping =
            looping;
    }

    void Sound::setVolume(
        float volume
    )
    {
        if (volume < 0.0f)
        {
            volume = 0.0f;
        }

        m_volume = volume;

        if (
            m_impl
            &&
            m_impl->voice
        )
        {
            m_impl->voice->SetVolume(
                volume
            );
        }
    }

    float Sound::getVolume() const
    {
        return m_volume;
    }

    bool Sound::isLooping() const
    {
        return m_looping;
    }

    bool Sound::isPaused() const
    {
        return
            m_state
            ==
            State::Paused;
    }

    void Sound::setPitch(
        float pitch
    )
    {
        if (pitch <= 0.0f)
        {
            pitch = 0.01f;
        }

        m_pitch = pitch;

        if (
            m_impl
            &&
            m_impl->voice
        )
        {
            m_impl->voice
                ->SetFrequencyRatio(
                    pitch
                );
        }
    }

    float Sound::getPitch() const
    {
        return m_pitch;
    }
}