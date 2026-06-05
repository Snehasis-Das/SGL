#include "audio_device.h"

#include <objbase.h>

namespace sgl
{
    AudioDevice::AudioDevice()
        :
        m_engine(nullptr),
        m_masterVoice(nullptr)
    {
    }

    AudioDevice::~AudioDevice()
    {
        shutdown();
    }

    AudioDevice&
    AudioDevice::get()
    {
        static AudioDevice device;

        return device;
    }

    bool AudioDevice::initialize()
    {
        if (m_engine)
        {
            return true;
        }

        HRESULT hr =
            CoInitializeEx(
                nullptr,
                COINIT_MULTITHREADED
            );

        if (
            FAILED(hr)
            &&
            hr != RPC_E_CHANGED_MODE
        )
        {
            return false;
        }

        hr =
            XAudio2Create(
                &m_engine,
                0
            );

        if (FAILED(hr))
        {
            m_engine = nullptr;

            return false;
        }

        hr =
            m_engine->CreateMasteringVoice(
                &m_masterVoice
            );

        if (FAILED(hr))
        {
            m_engine->Release();

            m_engine = nullptr;

            return false;
        }

        return true;
    }

    void AudioDevice::shutdown()
    {
        if (m_masterVoice)
        {
            m_masterVoice->DestroyVoice();

            m_masterVoice = nullptr;
        }

        if (m_engine)
        {
            m_engine->Release();

            m_engine = nullptr;
        }

        CoUninitialize();
    }

    IXAudio2*
    AudioDevice::getEngine() const
    {
        return m_engine;
    }
}