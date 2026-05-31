// ============================================
// sgl/2d/sprite.h
// ============================================

#pragma once

#include <string>
#include <vector>
#include <unordered_map>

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
        Sprite(int width, int height, int channels);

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

        bool setPixel(
            int x,
            int y,
            Color color
        );

        // ====================================
        // Info
        // ====================================

        int getWidth() const;
        int getHeight() const;
        int getChannels() const;

        void setWidth(int value);
        void setHeight(int value);
        void setChannels(int value);

        bool isValid() const;

        static Sprite createFromArray(
            const std::vector<std::vector<int>>& data,

            const std::unordered_map<
                int,
                Color
            >& colorMap
        );

    private:

        int m_width;
        int m_height;
        int m_channels;

        std::vector<unsigned char>
            m_pixels;
    };
}