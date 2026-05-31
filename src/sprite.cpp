// ============================================
// sgl/2d/sprite.cpp
// ============================================

#include "sgl/2d/sprite.h"

// ============================================
// stb_image
// ============================================

#define STB_IMAGE_IMPLEMENTATION
#include "sgl/external/stb_image.h"

namespace sgl
{
    // ========================================
    // Constructors
    // ========================================

    Sprite::Sprite() :
        m_width(0),
        m_height(0),
        m_channels(0)
    {
    }

    Sprite::Sprite(int width, int height, int channels)
        :
        m_width(width),
        m_height(height),
        m_channels(channels)
    {
        m_pixels.resize(width*height*channels);
    }

    Sprite::Sprite(
        const std::string& filepath
    )
        :
        m_width(0),
        m_height(0),
        m_channels(0)
    {
        loadFromFile(filepath);
    }

    // ========================================
    // Load From File
    // ========================================

    bool Sprite::loadFromFile(
        const std::string& filepath
    )
    {
        int width;
        int height;
        int channels;

        unsigned char* data =
            stbi_load(
                filepath.c_str(),

                &width,
                &height,
                &channels,

                4
            );

        if (!data)
        {
            return false;
        }

        m_width = width;
        m_height = height;
        m_channels = 4;

        size_t pixelCount =
            static_cast<size_t>(
                width *
                height *
                4
            );

        m_pixels.resize(pixelCount);

        for (
            size_t i = 0;
            i < pixelCount;
            i++
        )
        {
            m_pixels[i] = data[i];
        }

        stbi_image_free(data);

        return true;
    }

    // ========================================
    // Pixel Sampling
    // ========================================

    Color Sprite::getPixel(
        int x,
        int y
    ) const
    {
        // ================================
        // Bounds Check
        // ================================

        if (
            x < 0 ||
            y < 0 ||
            x >= m_width ||
            y >= m_height
        )
        {
            return Color(255, 0, 255);
        }

        int index =
            (
                y * m_width + x
            ) * 4;

        return Color(
            m_pixels[index + 0],
            m_pixels[index + 1],
            m_pixels[index + 2],
            m_pixels[index + 3]
        );
    }

    bool Sprite::setPixel(
        int x,
        int y,
        Color color
    )
    {
        if (
            x < 0
            ||
            x >= m_width
            ||
            y < 0
            ||
            y >= m_height
        )
        {
            return false;
        }

        int index =
            (
                y * m_width + x
            ) * 4;

        m_pixels[index + 0] =
            color.r;

        m_pixels[index + 1] =
            color.g;

        m_pixels[index + 2] =
            color.b;

        m_pixels[index + 3] =
            color.a;

        return true;
    }

    // ========================================
    // Getters
    // ========================================

    int Sprite::getWidth() const
    {
        return m_width;
    }

    int Sprite::getHeight() const
    {
        return m_height;
    }

    int Sprite::getChannels() const
    {
        return m_channels;
    }

    void Sprite::setWidth(int value)
    {
        m_width =  value;
    }
    void Sprite::setHeight(int value) {
        m_height = value;
    }
    void Sprite::setChannels(int value) {
        m_channels = value;
    }

    bool Sprite::isValid() const
    {
        return
            !m_pixels.empty();
    }

    Sprite Sprite::createFromArray(
        const std::vector<std::vector<int>>& data,

        const std::unordered_map<
            int,
            Color
        >& colorMap
    )
    {
        Sprite sprite;

        if (data.empty())
        {
            return sprite;
        }

        if (data[0].empty())
        {
            return sprite;
        }

        int height =
            (int)data.size();

        int width =
            (int)data[0].size();

        sprite.m_width =
            width;

        sprite.m_height =
            height;

        sprite.m_channels =
            4;

        sprite.m_pixels.resize(
            width * height * 4
        );

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                int value =
                    data[y][x];

                Color color;

                auto it =
                    colorMap.find(value);

                if (
                    it != colorMap.end()
                )
                {
                    color =
                        it->second;
                }
                else
                {
                    color =
                        Color(
                            255,
                            0,
                            255
                        );
                }

                int index =
                    (
                        y * width + x
                    ) * 4;

                sprite.m_pixels[index + 0] =
                    color.r;

                sprite.m_pixels[index + 1] =
                    color.g;

                sprite.m_pixels[index + 2] =
                    color.b;

                sprite.m_pixels[index + 3] =
                    color.a;
            }
        }

        return sprite;
    }
}