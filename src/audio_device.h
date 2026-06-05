#pragma once

#include <xaudio2.h>

namespace sgl
{
    class AudioDevice
    {
    public:

        static AudioDevice& get();

        bool initialize();

        void shutdown();

        IXAudio2* getEngine() const;

    private:

        AudioDevice();

        ~AudioDevice();

        AudioDevice(
            const AudioDevice&
        ) = delete;

        AudioDevice& operator=(
            const AudioDevice&
        ) = delete;

    private:

        IXAudio2* m_engine;

        IXAudio2MasteringVoice*
            m_masterVoice;
    };
}