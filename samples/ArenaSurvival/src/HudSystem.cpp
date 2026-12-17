#include "Systems/HudSystem.hpp"

#include "Components/Health.hpp"
#include "Components/Player.hpp"
#include "Components/Sprite.hpp"
#include "Drawing.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Resources/Arena.hpp"
#include "Resources/Run.hpp"

#include <array>
#include <format>
#include <raylib.h>
#include <string>

namespace ArenaSurvival
{

namespace
{

struct UpgradeCard
{
    const char* key;

    const char* effect;

    Sprite sprite;
};

constexpr auto upgradeCards = std::to_array<UpgradeCard>({
    {.key = "1", .effect = "+1 blade", .sprite = Sprite::Blade},
    {.key = "2", .effect = "+25% throw speed", .sprite = Sprite::Javelin},
    {.key = "3", .effect = "+25 health", .sprite = Sprite::Gladiator},
});

auto formatTime(
    float seconds
) -> std::string
{
    const auto total = static_cast<int>(seconds);

    return std::format("{}:{:02}", total / 60, total % 60);
}

auto drawKey(
    const char* key, Vector2 center
) -> void
{
    const auto width = static_cast<float>(MeasureText(key, 20)) + 20.0F;

    DrawRectangleRec(
        {.x = center.x - (width / 2.0F), .y = center.y - 16.0F, .width = width, .height = 32.0F},
        Palette::Ivory
    );

    drawCentered(key, center, 20, Palette::StoneJoint);
}

auto drawHealth(
    const Health& health
) -> void
{
    constexpr auto width = 260;

    const auto low = health.current * 10 <= health.maximum * 3;

    DrawRectangle(32, 20, width, 24, Palette::StoneJoint);

    DrawRectangle(
        32, 20, width * health.current / health.maximum, 24, low ? Palette::Danger : Palette::Hero
    );

    DrawText(
        std::format("{}/{}", health.current, health.maximum).c_str(), 40, 22, 20, Palette::Ivory
    );
}

auto drawCoins(
    const Run& run
) -> void
{
    const auto text = std::format("{}/{}", run.coins, run.upgradeCost);

    const auto x = Arena::width - 32 - MeasureText(text.c_str(), 20);

    DrawText(text.c_str(), x, 22, 20, Palette::Ivory);

    drawSprite(Sprite::Coin, {.position = {.x = static_cast<float>(x) - 18.0F, .y = 31.0F}});
}

auto drawUpgrades() -> void
{
    constexpr auto width = 250.0F;

    constexpr auto height = 190.0F;

    constexpr auto gap = 24.0F;

    constexpr auto count = static_cast<float>(upgradeCards.size());

    DrawRectangle(0, 0, Arena::width, Arena::height, Fade(BLACK, 0.55F));

    auto x = Arena::center.x - (((width * count) + (gap * (count - 1.0F))) / 2.0F);

    for (const auto& card : upgradeCards)
    {
        const auto y = Arena::center.y - (height / 2.0F);

        const auto middle = x + (width / 2.0F);

        DrawRectangleRec({.x = x, .y = y, .width = width, .height = height}, Palette::Sand);

        drawSprite(card.sprite, {.position = {.x = middle, .y = y + 48.0F}});

        drawCentered(card.effect, {.x = middle, .y = y + 102.0F}, 20, Palette::StoneJoint);

        drawKey(card.key, {.x = middle, .y = y + 152.0F});

        x += width + gap;
    }
}

auto drawResult(
    const Run& run
) -> void
{
    const auto center = Arena::center;

    DrawRectangle(0, 0, Arena::width, Arena::height, Fade(BLACK, 0.65F));

    drawCentered(
        formatTime(run.elapsed).c_str(), {.x = center.x, .y = center.y - 70.0F}, 100, Palette::Ivory
    );

    drawCentered(
        std::format("{} beasts slain", run.kills).c_str(),
        {.x = center.x, .y = center.y + 20.0F},
        30,
        Palette::Ivory
    );

    drawKey("Enter", {.x = center.x - 70.0F, .y = center.y + 100.0F});

    drawCentered(
        "Fight again", {.x = center.x + 40.0F, .y = center.y + 100.0F}, 20, Palette::Ivory
    );
}

} // namespace

auto HudSystem::operator()(
    ECS::SystemContext& context
) -> void
{
    const auto& run = context.resource<Run>();

    for (auto [player, health] : context.query<Player, Health>().build())
    {
        drawHealth(health);
    }

    drawCoins(run);

    if (run.state == RunState::Over)
    {
        drawResult(run);

        return;
    }

    drawCentered(
        formatTime(run.elapsed).c_str(), {.x = Arena::center.x, .y = 32.0F}, 40, Palette::Ivory
    );

    if (run.state == RunState::Upgrading)
    {
        drawUpgrades();
    }
}

} // namespace ArenaSurvival
