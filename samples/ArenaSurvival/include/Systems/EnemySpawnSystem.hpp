#pragma once

#include "Components/Enemy.hpp"
#include "Components/Position.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"

#include <raylib.h>


namespace ArenaSurvival
{


struct EnemySpawnSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        static float timer = 0.0F;

        timer +=
            context.deltaTime();

        if (timer < 1.0F)
        {
            return;
        }

        timer = 0.0F;

        const auto side =
            GetRandomValue(
                0,
                3
            );

        float x = 0.0F;
        float y = 0.0F;

        switch (side)
        {
        case 0:
            x = -20.0F;
            y = static_cast<float>(
                GetRandomValue(
                    0,
                    720
                )
            );
            break;

        case 1:
            x = 1300.0F;
            y = static_cast<float>(
                GetRandomValue(
                    0,
                    720
                )
            );
            break;

        case 2:
            x = static_cast<float>(
                GetRandomValue(
                    0,
                    1280
                )
            );
            y = -20.0F;
            break;

        default:
            x = static_cast<float>(
                GetRandomValue(
                    0,
                    1280
                )
            );
            y = 740.0F;
            break;
        }

        auto& commands =
            context.commands();

        const auto entity =
            context.createEntity();

        commands.add(
            entity,
            Enemy{}
        );

        commands.add(
            entity,
            Position{
                .x = x,
                .y = y
            }
        );

        commands.add(
            entity,
            Velocity{}
        );
    }
};


}
