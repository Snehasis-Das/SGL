#include <memory>
#include <vector>
#include <string>
#include <cmath>

#include "sgl/core/graphics.h"
#include "sgl/input/keyboard.h"

#include "sgl/audio/sound.h"
#include "sgl/audio/sound_buffer.h"

constexpr float PI =
    3.14159265358979323846f;

sgl::SoundBuffer createTone(
    float frequency,
    float durationSeconds
)
{
    const int sampleRate = 44100;
    const int channels = 1;
    const int bitsPerSample = 16;

    int sampleCount =
        (int)(
            sampleRate *
            durationSeconds
        );

    std::vector<uint8_t> samples(
        sampleCount * 2
    );

    int16_t* pcm =
        reinterpret_cast<
            int16_t*
        >(
            samples.data()
        );

    for(
        int i = 0;
        i < sampleCount;
        i++
    )
    {
        float t =
            (float)i /
            sampleRate;

        float value =
            sinf(
                2.0f *
                PI *
                frequency *
                t
            );

        pcm[i] =
            (int16_t)(
                value *
                30000.0f
            );
    }

    sgl::SoundBuffer buffer;

    buffer.create(
        samples,
        sampleRate,
        channels,
        bitsPerSample
    );

    return buffer;
}

class Piano
{
public:

    Piano()
    {
        for(
            int i = 0;
            i < 26;
            i++
        )
        {
            float freq =
                220.0f *
                powf(
                    1.059463094f,
                    (float)i
                );

            m_buffers[i] =
                createTone(
                    freq,
                    0.25f
                );

            m_sounds[i] =
                std::make_unique<
                    sgl::Sound
                >(
                    m_buffers[i]
                );

            m_sounds[i]
                ->setVolume(
                    0.35f
                );
        }
    }

    void playLetter(
        char c
    )
    {
        if(
            c < 'A'
            ||
            c > 'Z'
        )
        {
            return;
        }

        m_sounds[
            c - 'A'
        ]->play();
    }

    void updateKeyboard()
    {
        for(
            int i = 0;
            i < 26;
            i++
        )
        {
            if(
                sgl::isKeyPressed(
                    static_cast<
                        sgl::Key
                    >(
                        'A' + i
                    )
                )
            )
            {
                m_sounds[i]
                    ->play();
            }
        }
    }

private:

    sgl::SoundBuffer
        m_buffers[26];

    std::unique_ptr<
        sgl::Sound
    > m_sounds[26];
};

class MelodyPlayer
{
public:

    MelodyPlayer(
        Piano& piano,
        const std::string& melody
    )
        :
        m_piano(piano),
        m_melody(melody),
        m_playing(false),
        m_index(0),
        m_noteDuration(0.28),
        m_lastTime(0.0)
    {
    }

    void toggle()
    {
        m_playing = !m_playing;

        if(m_playing)
        {
            m_index = 0;

            m_lastTime =
                sgl::getTime();
        }
    }

    void update()
    {
        if(!m_playing)
        {
            return;
        }

        double currentTime =
            sgl::getTime();

        if(
            currentTime - m_lastTime
            <
            m_noteDuration
        )
        {
            return;
        }

        m_lastTime =
            currentTime;

        m_piano.playLetter(
            m_melody[m_index]
        );

        m_index++;

        if(
            m_index
            >=
            (int)m_melody.size()
        )
        {
            m_index = 0;
        }
    }

private:

    Piano& m_piano;

    std::string m_melody;

    bool m_playing;

    int m_index;

    double m_noteDuration;

    double m_lastTime;
};

int main()
{
    sgl::createWindow(
        800,
        600,
        "SGL Audio Piano"
    );

    Piano piano;

    MelodyPlayer melody(
        piano,
        "ACEGJMOQTVXZXVTQOMJGECA"
    );

    while(
        sgl::running()
    )
    {
        sgl::processEvents();

        if(
            sgl::isKeyPressed(
                sgl::Key::SPACE
            )
        )
        {
            melody.toggle();
        }

        piano.updateKeyboard();

        melody.update();

        sgl::clear(
            sgl::Color(
                20,
                20,
                30
            )
        );

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}