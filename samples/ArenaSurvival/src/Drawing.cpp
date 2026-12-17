#include "Drawing.hpp"

#include "Components/Pose.hpp"
#include "Components/Sprite.hpp"

#include <raylib.h>
#include <raymath.h>

namespace ArenaSurvival
{

namespace
{

constexpr Color Shadow{.r = 60, .g = 40, .b = 20, .a = 60};

constexpr Color Wood{.r = 112, .g = 72, .b = 40, .a = 255};

constexpr Color WolfFur{.r = 112, .g = 114, .b = 122, .a = 255};

constexpr Color BoarHide{.r = 124, .g = 78, .b = 50, .a = 255};

constexpr Color BullHide{.r = 62, .g = 44, .b = 40, .a = 255};

constexpr auto at(
    float forward, float side
) -> Vector2
{
    return {.x = forward, .y = side};
}

class Brush
{
public:

    Brush(
        const Pose& pose, bool flashing
    )
        : pose_(pose)
        , flashing_(flashing)
    {
    }

    auto circle(
        Vector2 offset, float radius, Color color
    ) const -> void
    {
        DrawCircleV(place(offset), radius, tint(color));
    }

    auto line(
        Vector2 from, Vector2 to, float thickness, Color color
    ) const -> void
    {
        DrawLineEx(place(from), place(to), thickness, tint(color));
    }

    auto triangle(
        Vector2 tip, Vector2 left, Vector2 right, Color color
    ) const -> void
    {
        DrawTriangle(place(tip), place(left), place(right), tint(color));
    }

    auto shadow(
        float radius
    ) const -> void
    {
        DrawCircleV(pose_.position + Vector2{.x = 3.0F, .y = 5.0F}, radius, Shadow);
    }

private:

    [[nodiscard]]
    auto place(
        Vector2 offset
    ) const -> Vector2
    {
        return pose_.position + Vector2Rotate(offset, pose_.angle);
    }

    [[nodiscard]]
    auto tint(
        Color color
    ) const -> Color
    {
        return flashing_ ? ColorLerp(color, WHITE, 0.65F) : color;
    }

    Pose pose_;

    bool flashing_;
};

auto drawGladiator(
    const Brush& brush
) -> void
{
    brush.shadow(19.0F);

    brush.line(at(6, 17), at(34, 17), 3.0F, Wood);

    brush.triangle(at(42, 17), at(33, 13), at(33, 21), Palette::Steel);

    brush.circle(at(0, 0), 18.0F, Palette::Hero);

    brush.circle(at(6, -13), 11.0F, Palette::Steel);

    brush.circle(at(6, -13), 4.0F, Palette::Hero);

    brush.circle(at(1, 0), 10.0F, Palette::Steel);

    brush.line(at(-12, 0), at(10, 0), 5.0F, Palette::Ivory);
}

auto drawWolf(
    const Brush& brush
) -> void
{
    brush.shadow(12.0F);

    brush.line(at(-10, 0), at(-22, 3), 4.0F, WolfFur);

    brush.circle(at(-3, 0), 10.0F, WolfFur);

    brush.triangle(at(19, 0), at(2, -9), at(2, 9), WolfFur);

    brush.triangle(at(1, -13), at(-3, -5), at(6, -5), Palette::StoneJoint);

    brush.triangle(at(1, 13), at(6, 5), at(-3, 5), Palette::StoneJoint);
}

auto drawBoar(
    const Brush& brush
) -> void
{
    brush.shadow(17.0F);

    brush.circle(at(-4, 0), 16.0F, BoarHide);

    brush.circle(at(11, 0), 10.0F, BoarHide);

    brush.line(at(-18, 0), at(6, 0), 5.0F, BullHide);

    brush.line(at(14, -8), at(23, -9), 3.0F, Palette::Ivory);

    brush.line(at(14, 8), at(23, 9), 3.0F, Palette::Ivory);

    brush.circle(at(19, 0), 4.0F, BullHide);
}

auto drawBull(
    const Brush& brush
) -> void
{
    brush.shadow(28.0F);

    brush.circle(at(-8, 0), 26.0F, BullHide);

    brush.circle(at(8, 0), 21.0F, BullHide);

    brush.line(at(22, -10), at(22, -24), 6.0F, Palette::Ivory);

    brush.line(at(22, 10), at(22, 24), 6.0F, Palette::Ivory);

    brush.triangle(at(37, -27), at(20, -27), at(20, -20), Palette::Ivory);

    brush.triangle(at(37, 27), at(20, 20), at(20, 27), Palette::Ivory);

    brush.circle(at(23, 0), 12.0F, BoarHide);
}

auto drawJavelin(
    const Brush& brush
) -> void
{
    brush.line(at(-18, 0), at(10, 0), 3.0F, Wood);

    brush.triangle(at(19, 0), at(9, -4), at(9, 4), Palette::Steel);
}

auto drawBlade(
    const Brush& brush
) -> void
{
    brush.line(at(-18, 0), at(-8, 0), 5.0F, Wood);

    brush.line(at(-8, -7), at(-8, 7), 4.0F, Palette::Coin);

    brush.line(at(-6, 0), at(12, 0), 8.0F, Palette::Steel);

    brush.triangle(at(22, 0), at(12, -4), at(12, 4), Palette::Steel);
}

auto drawCoin(
    const Brush& brush
) -> void
{
    brush.shadow(7.0F);

    brush.circle(at(0, 0), 7.0F, ColorBrightness(Palette::Coin, -0.35F));

    brush.circle(at(0, 0), 5.0F, Palette::Coin);
}

} // namespace

auto drawSprite(
    Sprite sprite, const Pose& pose, bool flashing
) -> void
{
    const Brush brush(pose, flashing);

    switch (sprite)
    {
    case Sprite::Gladiator:
        drawGladiator(brush);
        break;

    case Sprite::Wolf:
        drawWolf(brush);
        break;

    case Sprite::Boar:
        drawBoar(brush);
        break;

    case Sprite::Bull:
        drawBull(brush);
        break;

    case Sprite::Javelin:
        drawJavelin(brush);
        break;

    case Sprite::Blade:
        drawBlade(brush);
        break;

    case Sprite::Coin:
        drawCoin(brush);
        break;
    }
}

auto drawCentered(
    const char* text, Vector2 center, int size, Color color
) -> void
{
    DrawText(
        text,
        static_cast<int>(center.x) - (MeasureText(text, size) / 2),
        static_cast<int>(center.y) - (size / 2),
        size,
        color
    );
}

} // namespace ArenaSurvival
