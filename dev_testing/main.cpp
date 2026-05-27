#include <sgl/core/graphics.h>

#include <sgl/2d/shapes.h>

#include <sgl/math/constants.h>
#include <sgl/math/mat3.h>
#include <sgl/math/vec2.h>

#include <cmath>

int main()
{
    sgl::createWindow(
        1000,
        700,
        "SGL 2D Test"
    );

    float angle = 0.0f;

    while (sgl::running())
    {
        sgl::processEvents();

        sgl::clear(
            sgl::Color(
                20,
                20,
                30
            )
        );

        // =====================================
        // Rotation Matrix
        // =====================================

        float c =
            std::cos(angle);

        float s =
            std::sin(angle);

        sgl::Mat3 rotation =
            sgl::Mat3::identity();

        rotation.m[0][0] = c;
        rotation.m[0][1] = -s;

        rotation.m[1][0] = s;
        rotation.m[1][1] = c;

        // =====================================
        // Translate To Screen Center
        // =====================================

        sgl::Mat3 translation =
            sgl::Mat3::identity();

        translation.m[0][2] = 500.0f;
        translation.m[1][2] = 350.0f;

        // =====================================
        // Final Transform
        // =====================================

        sgl::Mat3 transform =
            translation * rotation;

        // =====================================
        // Rectangle
        // =====================================

        sgl::drawRect(
            sgl::Vec2(-100, -60),
            sgl::Vec2(200, 120),
            sgl::Color(255, 80, 80),
            true,
            transform
        );

        // =====================================
        // Triangle
        // =====================================

        sgl::drawTriangle(
            sgl::Vec2(0, -120),
            sgl::Vec2(120, 100),
            sgl::Vec2(-120, 100),
            sgl::Color(80, 255, 100),
            true,
            transform
        );

        // =====================================
        // Circle
        // =====================================

        sgl::drawCircle(
            sgl::Vec2(250, 0),
            60.0f,
            sgl::Color(80, 180, 255),
            true,
            transform
        );

        // =====================================
        // Polygon
        // =====================================

        sgl::Vec2 polygon[] =
        {
            sgl::Vec2(-50, -80),
            sgl::Vec2(60, -60),
            sgl::Vec2(100, 20),
            sgl::Vec2(40, 100),
            sgl::Vec2(-70, 60)
        };

        sgl::drawPolygon(
            polygon,
            5,
            sgl::Color(255, 220, 80),
            true,
            transform
        );

        // =====================================
        // Outline Shapes
        // =====================================

        sgl::drawRect(
            sgl::Vec2(-350, -80),
            sgl::Vec2(140, 160),
            sgl::Color(255, 255, 255),
            false,
            transform
        );

        sgl::drawCircle(
            sgl::Vec2(-250, 0),
            70,
            sgl::Color(255, 255, 255),
            false,
            transform
        );

        // =====================================
        // Present
        // =====================================

        sgl::present();

        angle += 0.001f;
    }

    sgl::destroyWindow();

    return 0;
}