#include "sgl/audio/sound_buffer.h"

#define DR_WAV_IMPLEMENTATION
#include "sgl/external/dr_wav.h"

namespace sgl
{
    SoundBuffer::SoundBuffer()
        :
        m_audioFormat(0),
        m_sampleRate(0),
        m_channelCount(0),
        m_bitsPerSample(0)
    {
    }

    SoundBuffer::SoundBuffer(
        const std::string& filepath
    )
        :
        SoundBuffer()
    {
        loadFromFile(
            filepath
        );
    }

    bool SoundBuffer::loadFromFile(
        const std::string& filepath
    )
    {
        m_audioFormat = 0;

        m_sampleRate = 0;

        m_channelCount = 0;

        m_bitsPerSample = 0;

        m_samples.clear();

        drwav wav;

        if (
            !drwav_init_file(
                &wav,
                filepath.c_str(),
                nullptr
            )
        )
        {
            return false;
        }

        m_audioFormat = 1;

        m_sampleRate =
            (int)wav.sampleRate;

        m_channelCount =
            (int)wav.channels;

        m_bitsPerSample =
            (int)(
                wav.bitsPerSample
            );

        drwav_uint64 totalBytes =
            wav.dataChunkDataSize;

        m_samples.resize(
            (size_t)totalBytes
        );

        drwav_read_raw(
            &wav,
            totalBytes,
            m_samples.data()
        );

        drwav_uninit(
            &wav
        );

        return true;
    }

    bool SoundBuffer::isValid() const
    {
        return
            !m_samples.empty();
    }

    int SoundBuffer::getSampleRate() const
    {
        return m_sampleRate;
    }

    int SoundBuffer::getChannelCount() const
    {
        return m_channelCount;
    }

    int SoundBuffer::getBitsPerSample() const
    {
        return m_bitsPerSample;
    }

    float SoundBuffer::getDuration() const
    {
        if (m_samples.empty())
        {
            return 0.0f;
        }

        int bytesPerFrame =
            (m_bitsPerSample / 8)
            *
            m_channelCount;

        if (bytesPerFrame == 0)
        {
            return 0.0f;
        }

        return
            (float)m_samples.size()
            /
            (float)bytesPerFrame
            /
            (float)m_sampleRate;
    }

    size_t SoundBuffer::getSampleCount() const
    {
        return m_samples.size();
    }

    const std::vector<uint8_t>&
    SoundBuffer::getSamples() const
    {
        return m_samples;
    }

    std::vector<uint8_t>&
    SoundBuffer::getSamples()
    {
        return m_samples;
    }

    uint8_t*
    SoundBuffer::getData()
    {
        return
            m_samples.empty()
            ?
            nullptr
            :
            m_samples.data();
    }

    const uint8_t*
    SoundBuffer::getData() const
    {
        return
            m_samples.empty()
            ?
            nullptr
            :
            m_samples.data();
    }

    void SoundBuffer::clear()
    {
        m_audioFormat = 0;

        m_sampleRate = 0;

        m_channelCount = 0;

        m_bitsPerSample = 0;

        m_samples.clear();
    }

    bool SoundBuffer::create(
        const std::vector<uint8_t>& samples,

        int sampleRate,
        int channelCount,
        int bitsPerSample
    )
    {
        if (
            samples.empty()
            ||
            sampleRate <= 0
            ||
            channelCount <= 0
            ||
            bitsPerSample <= 0
        )
        {
            return false;
        }

        m_audioFormat = 1;

        m_sampleRate = sampleRate;

        m_channelCount = channelCount;

        m_bitsPerSample = bitsPerSample;

        m_samples = samples;

        return true;
    }
}