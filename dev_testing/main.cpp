#include <sgl/core/graphics.h>
#include <sgl/input/keyboard.h>
#include <sgl/2d/shapes.h>
#include <unordered_map>
#include <sgl/2d/sprite.h>
#include <sgl/2d/transform.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

enum TileType
{
    TILE_PADDING = 0,
    TILE_WATER,
    TILE_LAND,
    TILE_SHORE
};

class Map
{
public:

    Map(int mapWidth, int mapHeight, int screenWidth, int screenHeight)
    {
        m_mapWidth = mapWidth;
        m_mapHeight = mapHeight;

        m_screenWidth = screenWidth;
        m_screenHeight = screenHeight;

        m_padding = 50;

        int totalWidth = mapWidth + m_padding * 2;
        int totalHeight = mapHeight + m_padding * 2;

        m_tiles.resize(
            totalHeight,
            std::vector<int>(totalWidth, TILE_PADDING)
        );

        m_colorMap[TILE_PADDING] =
            sgl::Color(15, 20, 40);

        m_colorMap[TILE_WATER] =
            sgl::Color(40, 90, 220);

        m_colorMap[TILE_LAND] =
            sgl::Color(60, 170, 70);

        m_colorMap[TILE_SHORE] =
            sgl::Color(220, 200, 90);
    }

    void generate()
    {
        int startX = m_padding;
        int startY = m_padding;

        int endX = startX + m_mapWidth;
        int endY = startY + m_mapHeight;

        for (int y = startY; y < endY; y++)
        {
            for (int x = startX; x < endX; x++)
            {
                m_tiles[y][x] = TILE_WATER;
            }
        }

        int islandCount = 12 + rand() % 5;

        for (int i = 0; i < islandCount; i++)
        {
            int centerX = startX + rand() % m_mapWidth;
            int centerY = startY + rand() % m_mapHeight;

            int radius = 10 + rand() % 18;

            for (int y = centerY - radius; y <= centerY + radius; y++)
            {
                for (int x = centerX - radius; x <= centerX + radius; x++)
                {
                    if (x < startX || x >= endX || y < startY || y >= endY)
                    {
                        continue;
                    }

                    float dx = (float)(x - centerX);
                    float dy = (float)(y - centerY);

                    float distance = std::sqrt(dx * dx + dy * dy);

                    float noise = (float)(rand() % 100) / 100.0f;
                    float threshold = radius * (0.7f + noise * 0.4f);

                    if (distance < threshold)
                    {
                        m_tiles[y][x] = TILE_LAND;
                    }
                }
            }
        }

        for (int y = startY + 1; y < endY - 1; y++)
        {
            for (int x = startX + 1; x < endX - 1; x++)
            {
                if (m_tiles[y][x] != TILE_LAND)
                {
                    continue;
                }

                bool nearWater = false;

                for (int oy = -1; oy <= 1; oy++)
                {
                    for (int ox = -1; ox <= 1; ox++)
                    {
                        if (ox == 0 && oy == 0)
                        {
                            continue;
                        }

                        if (m_tiles[y + oy][x + ox] == TILE_WATER)
                        {
                            nearWater = true;
                        }
                    }
                }

                if (nearWater)
                {
                    m_tiles[y][x] = TILE_SHORE;
                }
            }
        }

        m_sprite =
        sgl::Sprite::createFromArray(
            m_tiles,
            m_colorMap
        );
    }

    void draw(
        float playerX,
        float playerY,

        int tileSize
    )
    {
        float scale =
            (float)tileSize;

        float offsetX =
            m_screenWidth * 0.5f
            -
            playerX * scale;

        float offsetY =
            m_screenHeight * 0.5f
            -
            playerY * scale;

        sgl::Mat3 transform =
            sgl::makeTRS(
                sgl::Vec2(
                    offsetX,
                    offsetY
                ),

                0.0f,

                sgl::Vec2(
                    scale,
                    scale
                )
            );

        sgl::drawRect(
            sgl::Vec2(
                0,
                0
            ),

            sgl::Vec2(
                (float)m_sprite.getWidth(),
                (float)m_sprite.getHeight()
            ),

            m_sprite,

            transform
        );
    }

    bool isWalkable(int x, int y) const
    {
        if (
            y < 0 ||
            y >= (int)m_tiles.size() ||
            x < 0 ||
            x >= (int)m_tiles[0].size()
        )
        {
            return false;
        }

        return m_tiles[y][x] != TILE_PADDING;
    }

    int getSpawnX() const
    {
        for (int y = 0; y < (int)m_tiles.size(); y++)
        {
            for (int x = 0; x < (int)m_tiles[0].size(); x++)
            {
                if (m_tiles[y][x] == TILE_LAND)
                {
                    return x;
                }
            }
        }

        return 0;
    }

    int getSpawnY() const
    {
        for (int y = 0; y < (int)m_tiles.size(); y++)
        {
            for (int x = 0; x < (int)m_tiles[0].size(); x++)
            {
                if (m_tiles[y][x] == TILE_LAND)
                {
                    return y;
                }
            }
        }

        return 0;
    }

private:

    int m_mapWidth;
    int m_mapHeight;

    int m_screenWidth;
    int m_screenHeight;

    int m_padding;

    std::vector<std::vector<int>> m_tiles;

    sgl::Sprite m_sprite;

    std::unordered_map<
        int,
        sgl::Color
    > m_colorMap;
};

class Player
{
public:

    Player()
    {
        m_x = 0;
        m_y = 0;
        m_speed = 0.08f;
    }

    void setPosition(float x, float y)
    {
        m_x = x;
        m_y = y;
    }

    void update(const Map& map)
    {
        float nextX = m_x;
        float nextY = m_y;

        if (sgl::isKeyDown(sgl::Key::W)) nextY -= m_speed;
        if (sgl::isKeyDown(sgl::Key::S)) nextY += m_speed;
        if (sgl::isKeyDown(sgl::Key::A)) nextX -= m_speed;
        if (sgl::isKeyDown(sgl::Key::D)) nextX += m_speed;

        if (map.isWalkable((int)nextX, (int)nextY))
        {
            m_x = nextX;
            m_y = nextY;
        }
    }

    void draw(int screenWidth, int screenHeight, int tileSize)
    {
        float px = screenWidth * 0.5f - tileSize * 0.5f;
        float py = screenHeight * 0.5f - tileSize * 0.5f;

        sgl::drawRect(
            sgl::Vec2(px, py),
            sgl::Vec2((float)tileSize, (float)tileSize),
            sgl::Color(220, 40, 40),
            true
        );
    }

    float getX() const { return m_x; }
    float getY() const { return m_y; }

private:

    float m_x;
    float m_y;
    float m_speed;
};

int main()
{
    srand((unsigned int)time(nullptr));

    int screenWidth = 800;
    int screenHeight = 600;

    int tileSize = 32;

    sgl::createWindow(screenWidth, screenHeight, "Ventura");

    Map map(80, 80, screenWidth, screenHeight);

    map.generate();

    Player player;

    player.setPosition(
        (float)map.getSpawnX(),
        (float)map.getSpawnY()
    );

    while (sgl::running())
    {
        sgl::processEvents();

        if (sgl::isKeyPressed(sgl::Key::UP))
        {
            tileSize += 4;

            if (tileSize > 96)
            {
                tileSize = 96;
            }
        }

        if (sgl::isKeyPressed(sgl::Key::DOWN))
        {
            tileSize -= 4;

            if (tileSize < 8)
            {
                tileSize = 8;
            }
        }

        player.update(map);

        sgl::clear(sgl::Color(10, 10, 10));

        map.draw(player.getX(), player.getY(), tileSize);

        player.draw(screenWidth, screenHeight, tileSize);

        sgl::present();
    }

    sgl::destroyWindow();

    return 0;
}