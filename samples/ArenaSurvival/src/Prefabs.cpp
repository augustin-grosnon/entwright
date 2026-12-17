#include "Prefabs.hpp"

#include "Components/Attack.hpp"
#include "Components/Blade.hpp"
#include "Components/Body.hpp"
#include "Components/Chaser.hpp"
#include "Components/Coin.hpp"
#include "Components/Enemy.hpp"
#include "Components/FloatingNumber.hpp"
#include "Components/Health.hpp"
#include "Components/Lifetime.hpp"
#include "Components/Pose.hpp"
#include "Components/Sprite.hpp"
#include "Components/Velocity.hpp"
#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Resources/Layers.hpp"

#include <raylib.h>
#include <raymath.h>

namespace ArenaSurvival
{

namespace
{

struct EnemyStats
{
    Sprite sprite;

    float radius;

    float speed;

    int health;

    int damage;

    int coins;
};

auto statsOf(
    EnemyKind kind
) -> EnemyStats
{
    switch (kind)
    {
    case EnemyKind::Wolf:
        return {
            .sprite = Sprite::Wolf,
            .radius = 13.0F,
            .speed = 150.0F,
            .health = 10,
            .damage = 6,
            .coins = 1,
        };

    case EnemyKind::Bull:
        return {
            .sprite = Sprite::Bull,
            .radius = 28.0F,
            .speed = 62.0F,
            .health = 90,
            .damage = 25,
            .coins = 5,
        };

    case EnemyKind::Boar:
        break;
    }

    return {
        .sprite = Sprite::Boar,
        .radius = 17.0F,
        .speed = 88.0F,
        .health = 20,
        .damage = 10,
        .coins = 1,
    };
}

} // namespace

auto spawnEnemy(
    ECS::SystemContext& context, EnemyKind kind, Vector2 position
) -> void
{
    const auto stats = statsOf(kind);

    const auto entity = context.createEntity();

    auto& commands = context.commands();

    commands.add(entity, Enemy{.coins = stats.coins});

    commands.add(entity, stats.sprite);

    commands.add(entity, Pose{.position = position});

    commands.add(entity, Velocity{});

    commands.add(entity, Chaser{.speed = stats.speed});

    commands.add(entity, Body{.radius = stats.radius});

    commands.add(entity, Attack{.damage = stats.damage});

    commands.add(
        entity, Health{.current = stats.health, .maximum = stats.health, .recoveryTime = 0.2F}
    );
}

auto spawnJavelin(
    ECS::SystemContext& context, Vector2 position, Vector2 direction
) -> void
{
    const auto entity = context.createEntity();

    auto& commands = context.commands();

    commands.add(entity, Sprite::Javelin);

    commands.add(entity, Pose{.position = position});

    commands.add(entity, Velocity{.value = direction * 620.0F});

    commands.add(entity, Body{.radius = 6.0F});

    commands.add(entity, Attack{.damage = 10});

    commands.add(entity, Lifetime{.remaining = 2.0F});

    commands.setLayer(entity, context.resource<Layers>().air);
}

auto spawnBlade(
    ECS::SystemContext& context, ECS::Entity owner
) -> void
{
    const auto entity = context.createEntity();

    auto& commands = context.commands();

    commands.add(entity, Blade{});

    commands.add(entity, Sprite::Blade);

    commands.add(entity, Pose{});

    commands.add(entity, Body{.radius = 15.0F});

    commands.add(entity, Attack{.damage = 8});

    commands.setParent(entity, owner);

    commands.setLayer(entity, context.resource<Layers>().air);
}

auto spawnCoin(
    ECS::SystemContext& context, Vector2 position
) -> void
{
    const auto entity = context.createEntity();

    auto& commands = context.commands();

    commands.add(entity, Coin{});

    commands.add(entity, Sprite::Coin);

    commands.add(entity, Pose{.position = position});

    commands.setLayer(entity, context.resource<Layers>().ground);
}

auto spawnNumber(
    ECS::SystemContext& context, Vector2 position, int value, Color color
) -> void
{
    const auto entity = context.createEntity();

    auto& commands = context.commands();

    commands.add(entity, FloatingNumber{.value = value, .color = color});

    commands.add(entity, Pose{.position = position + Vector2{.x = 0.0F, .y = -24.0F}});

    commands.add(entity, Velocity{.value = {.x = 0.0F, .y = -46.0F}});

    commands.add(entity, Lifetime{.remaining = 0.6F});
}

} // namespace ArenaSurvival
