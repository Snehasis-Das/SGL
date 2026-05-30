#include "sgl/2d/text.h"

#include "sgl/2d/shapes.h"
#include "sgl/2d/transform.h"

namespace sgl
{
    // =====================================
    // Constructor
    // =====================================

    BitmapFont::BitmapFont()
        :
        m_glyphWidth(0),
        m_glyphHeight(0)
    {
    }

    BitmapFont::BitmapFont(
        const std::string& path,

        int glyphWidth,
        int glyphHeight,

        const std::string& characterMap
    )
    {
        load(
            path,

            glyphWidth,
            glyphHeight,

            characterMap
        );
    }

    // =====================================
    // Load
    // =====================================

    bool BitmapFont::load(
        const std::string& path,

        int glyphWidth,
        int glyphHeight,

        const std::string& characterMap
    )
    {
        m_glyphWidth =
            glyphWidth;

        m_glyphHeight =
            glyphHeight;

        m_characterMap =
            characterMap;

        return
            m_texture.loadFromFile(path);
    }

    // =====================================
    // Valid
    // =====================================

    bool BitmapFont::isValid() const
    {
        return
            m_texture.isValid();
    }

    // =====================================
    // Texture
    // =====================================

    const Sprite&
    BitmapFont::getTexture() const
    {
        return m_texture;
    }

    // =====================================
    // Glyph Width
    // =====================================

    int BitmapFont::getGlyphWidth() const
    {
        return
            m_glyphWidth;
    }

    // =====================================
    // Glyph Height
    // =====================================

    int BitmapFont::getGlyphHeight() const
    {
        return
            m_glyphHeight;
    }

    // =====================================
    // Character Map
    // =====================================

    const std::string&
    BitmapFont::getCharacterMap() const
    {
        return
            m_characterMap;
    }

    // =====================================
    // Draw Text
    // =====================================

    void drawText(
        const std::string& text,

        const Vec2& position,

        BitmapFont& font,

        const Mat3& transform
    )
    {
        // =================================
        // Safety
        // =================================

        if (!font.isValid())
        {
            return;
        }

        // =================================
        // Font Data
        // =================================

        const Sprite& texture =
            font.getTexture();

        const std::string&
        characterMap =
            font.getCharacterMap();

        int glyphWidth =
            font.getGlyphWidth();

        int glyphHeight =
            font.getGlyphHeight();

        int atlasWidth =
            texture.getWidth();

        int atlasHeight =
            texture.getHeight();

        int columns =
            atlasWidth / glyphWidth;

        // =================================
        // Cursor
        // =================================

        float cursorX =
            position.x;

        float cursorY =
            position.y;

        // =================================
        // Render Characters
        // =================================

        for (char c : text)
        {
            // =============================
            // Newline
            // =============================

            if (c == '\n')
            {
                cursorX =
                    position.x;

                cursorY +=
                    glyphHeight;

                continue;
            }

            // =============================
            // Find Character
            // =============================

            size_t index =
                characterMap.find(c);

            // =============================
            // Unsupported Character
            // =============================

            if (
                index ==
                std::string::npos
            )
            {
                cursorX +=
                    glyphWidth;

                continue;
            }

            // =============================
            // Glyph Cell
            // =============================

            int glyphX =
                (int)(
                    index % columns
                );

            int glyphY =
                (int)(
                    index / columns
                );

            // =============================
            // UV Coordinates
            // =============================

            float u1 =
                (float)(
                    glyphX * glyphWidth
                )
                /
                (float)atlasWidth;

            float v1 =
                (float)(
                    glyphY * glyphHeight
                )
                /
                (float)atlasHeight;

            float u2 =
                (float)(
                    (glyphX + 1)
                    * glyphWidth
                )
                /
                (float)atlasWidth;

            float v2 =
                (float)(
                    (glyphY + 1)
                    * glyphHeight
                )
                /
                (float)atlasHeight;

            // =============================
            // Character Transform
            // =============================

            Mat3 charTransform =
                makeTranslation(
                    Vec2(
                        cursorX,
                        cursorY
                    )
                )
                *
                transform;

            // =============================
            // Draw Glyph
            // =============================

            drawRect(
                Vec2(
                    0,
                    0
                ),

                Vec2(
                    (float)glyphWidth,
                    (float)glyphHeight
                ),

                texture,

                Vec2(
                    u1,
                    v1
                ),

                Vec2(
                    u2,
                    v2
                ),

                charTransform
            );

            // =============================
            // Advance Cursor
            // =============================

            cursorX +=
                glyphWidth;
        }
    }
}