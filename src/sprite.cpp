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

    Sprite::Sprite()
        :
        m_width(0),
        m_height(0),
        m_channels(0)
    {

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

    bool Sprite::isValid() const
    {
        return
            !m_pixels.empty();
    }
}