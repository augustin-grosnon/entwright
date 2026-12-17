#ifndef SYSTEMS_CROWDSYSTEM_HPP
#define SYSTEMS_CROWDSYSTEM_HPP

#include "Components/Body.hpp"
#include "Components/Enemy.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Resources/Arena.hpp"

#include <cstddef>
#include <raymath.h>
#include <vector>

namespace ArenaSurvival
{

struct CrowdSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        separateEnemies(context);

        keepPlayerInside(context);
    }

private:

    struct Neighbor
    {
        Vector2* position;

        float radius;
    };

    static auto separateEnemies(
        ECS::SystemContext& context
    ) -> void
    {
        std::vector<Neighbor> enemies;

        for (auto [enemy, pose, body] : context.query<Enemy, Pose, Body>().build())
        {
            enemies.push_back({.position = &pose.position, .radius = body.radius});
        }

        for (std::size_t i = 0; i < enemies.size(); ++i)
        {
            for (std::size_t j = i + 1; j < enemies.size(); ++j)
            {
                separate(enemies[i], enemies[j]);
            }
        }
    }

    static auto separate(
        const Neighbor& first, const Neighbor& second
    ) -> void
    {
        const auto offset = *second.position - *first.position;

        const auto distance = Vector2Length(offset);

        const auto overlap = first.radius + second.radius - distance;

        if (overlap <= 0.0F || distance <= 0.0F)
        {
            return;
        }

        const auto push = offset * (overlap / distance / 2.0F);

        *first.position -= push;

        *second.position += push;
    }

    static auto keepPlayerInside(
        ECS::SystemContext& context
    ) -> void
    {
        constexpr auto floor = Arena::floor;

        for (auto [player, pose, body] : context.query<Player, Pose, Body>().build())
        {
            const Vector2 margin{.x = body.radius, .y = body.radius};

            const Vector2 start{.x = floor.x, .y = floor.y};

            const Vector2 size{.x = floor.width, .y = floor.height};

            pose.position = Vector2Clamp(pose.position, start + margin, start + size - margin);
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_CROWDSYSTEM_HPP
