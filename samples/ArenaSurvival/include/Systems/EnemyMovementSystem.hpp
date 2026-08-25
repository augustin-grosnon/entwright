#pragma once

#include "Components/Enemy.hpp"
#include "Components/Player.hpp"
#include "Components/Position.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"
#include <cmath>


namespace ArenaSurvival
{


struct EnemyMovementSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        constexpr auto speed = 100.0F;

        float playerX = 0.0F;
        float playerY = 0.0F;

        auto playerQuery =
            context.query<Player, Position>()
                .build();

        for (auto [player, position] : playerQuery)
        {
            playerX = position.x;
            playerY = position.y;
            break;
        }

        auto query =
            context.query<Enemy, Position, Velocity>()
                .build();

        for (auto [enemy, position, velocity] : query)
        {
            const auto dx =
                playerX - position.x;

            const auto dy =
                playerY - position.y;

            const auto length =
                std::sqrt(
                    (dx * dx) +
                    (dy * dy)
                );

            if (length <= 0.0F)
            {
                velocity.x = 0.0F;
                velocity.y = 0.0F;
                continue;
            }

            velocity.x =
                dx /
                length *
                speed;

            velocity.y =
                dy /
                length *
                speed;
        }
    }
};


}
