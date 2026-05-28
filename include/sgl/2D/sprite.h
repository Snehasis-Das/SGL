// ============================================
// sgl/2d/sprite.h
// ============================================

#pragma once

#include <string>
#include <vector>

#include "sgl/core/color.h"

namespace sgl
{
    class Sprite
    {
    public:

        // ====================================
        // Constructors
        // ====================================

        Sprite();

        explicit Sprite(
            const std::string& filepath
        );

        // ====================================
        // Loading
        // ====================================

        bool loadFromFile(
            const std::string& filepath
        );

        // ====================================
        // Pixel Sampling
        // ====================================

        Color getPixel(
            int x,
            int y
        ) const;

        // ====================================
        // Info
        // ====================================

        int getWidth() const;

        int getHeight() const;

        int getChannels() const;

        bool isValid() const;

    private:

        int m_width;
        int m_height;
        int m_channels;

        std::vector<unsigned char>
            m_pixels;
    };
}