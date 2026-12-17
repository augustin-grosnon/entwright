#include "Systems/RenderSystem.hpp"

#include "Components/FloatingNumber.hpp"
#include "Components/Pose.hpp"
#include "Components/Recovery.hpp"
#include "Components/Sprite.hpp"
#include "Drawing.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Resources/Arena.hpp"
#include "Resources/Layers.hpp"

#include <format>
#include <raylib.h>

namespace ArenaSurvival
{

namespace
{

auto drawFloor() -> void
{
    ClearBackground(Palette::Sand);

    for (auto ring = 1; ring <= 7; ++ring)
    {
        const auto radius = static_cast<float>(ring) * 90.0F;

        DrawRing(Arena::center, radius, radius + 3.0F, 0.0F, 360.0F, 96, Palette::SandLine);
    }
}

auto drawWall() -> void
{
    constexpr auto floor = Arena::floor;

    constexpr auto block = 64;

    constexpr auto top = static_cast<int>(floor.y);

    constexpr auto side = static_cast<int>(floor.x);

    constexpr auto bottom = static_cast<int>(floor.y + floor.height);

    constexpr auto right = static_cast<int>(floor.x + floor.width);

    DrawRectangle(0, 0, Arena::width, top, Palette::Stone);

    DrawRectangle(0, bottom, Arena::width, Arena::height - bottom, Palette::Stone);

    DrawRectangle(0, top, side, bottom - top, Palette::Stone);

    DrawRectangle(right, top, Arena::width - right, bottom - top, Palette::Stone);

    for (auto x = block; x < Arena::width; x += block)
    {
        DrawRectangle(x, bottom, 2, Arena::height - bottom, Palette::StoneJoint);
    }

    for (auto y = top + block; y < bottom; y += block)
    {
        DrawRectangle(0, y, side, 2, Palette::StoneJoint);

        DrawRectangle(right, y, Arena::width - right, 2, Palette::StoneJoint);
    }

    DrawRectangleLinesEx(floor, 4.0F, Palette::StoneJoint);
}

auto drawLayer(
    ECS::SystemContext& context, ECS::LayerID layer
) -> void
{
    auto query = context.query<Sprite, Pose>().optional<Recovery>().onlyLayer(layer).build();

    for (auto [sprite, pose, recovery] : query)
    {
        drawSprite(sprite, pose, recovery != nullptr);
    }
}

auto drawNumbers(
    ECS::SystemContext& context
) -> void
{
    for (auto [number, pose] : context.query<FloatingNumber, Pose>().build())
    {
        const auto text = std::format("{:+}", number.value);

        const Vector2 shadow{.x = pose.position.x + 2.0F, .y = pose.position.y + 2.0F};

        drawCentered(text.c_str(), shadow, 20, Palette::StoneJoint);

        drawCentered(text.c_str(), pose.position, 20, number.color);
    }
}

} // namespace

auto RenderSystem::operator()(
    ECS::SystemContext& context
) -> void
{
    const auto& layers = context.resource<Layers>();

    drawFloor();

    for (const auto layer : {layers.ground, ECS::DefaultLayer, layers.air})
    {
        drawLayer(context, layer);
    }

    drawNumbers(context);

    drawWall();
}

} // namespace ArenaSurvival
