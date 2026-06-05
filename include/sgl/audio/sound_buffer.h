#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace sgl
{
    class SoundBuffer
    {
    public:

        SoundBuffer();

        explicit SoundBuffer(
            const std::string& filepath
        );

        bool loadFromFile(
            const std::string& filepath
        );

        bool isValid() const;

        int getSampleRate() const;

        int getChannelCount() const;

        int getBitsPerSample() const;

        float getDuration() const;

        size_t getSampleCount() const;

        void clear();

        const std::vector<uint8_t>&
        getSamples() const;
        std::vector<uint8_t>&
        getSamples();
        uint8_t* getData();
        const uint8_t* getData() const;

        bool create(
            const std::vector<uint8_t>& samples,

            int sampleRate,
            int channelCount,
            int bitsPerSample
        );

        friend class Sound;

    private:

        uint16_t m_audioFormat;

        int m_sampleRate;
        int m_channelCount;
        int m_bitsPerSample;

        std::vector<uint8_t>
            m_samples;
    };
}