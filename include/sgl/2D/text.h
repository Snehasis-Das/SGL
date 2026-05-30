#pragma once

#include <string>

#include "sgl/core/color.h"

#include "sgl/math/vec2.h"
#include "sgl/math/mat3.h"

#include "sgl/2d/sprite.h"

namespace sgl
{
    class BitmapFont
    {
    public:

        BitmapFont();

        BitmapFont(
            const std::string& path,
            int glyphWidth,
            int glyphHeight,
            const std::string& characterMap
        );

        bool load(
            const std::string& path,
            int glyphWidth,
            int glyphHeight,
            const std::string& characterMap
        );

        bool isValid() const;

        const Sprite& getTexture() const;

        int getGlyphWidth() const;

        int getGlyphHeight() const;

        const std::string& getCharacterMap() const;

    private:

        Sprite m_texture;

        int m_glyphWidth;
        int m_glyphHeight;

        std::string m_characterMap;
    };

    void drawText(
        const std::string& text,

        const Vec2& position,

        BitmapFont& font,

        const Mat3& transform =
            Mat3::identity()
    );
}