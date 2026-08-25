#pragma once

#include "Components/Enemy.hpp"
#include "Components/Player.hpp"
#include "Components/Position.hpp"
#include "ECS/System/SystemContext.hpp"

#include <raylib.h>


namespace ArenaSurvival
{


struct RenderSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        renderEnemy(context);
        renderPlayer(context);
    }

private:

    static auto renderPlayer(
        ECS::SystemContext& context
    ) -> void
    {
        auto playerQuery =
            context.query<Player, Position>()
                .build();

        for (auto [player, position] : playerQuery)
        {
            DrawCircle(
                static_cast<int>(position.x),
                static_cast<int>(position.y),
                20.0F,
                BLUE
            );
        }
    }


    static auto renderEnemy(
        ECS::SystemContext& context
    ) -> void
    {
        auto enemyQuery =
            context.query<Enemy, Position>()
                .build();

        for (auto [enemy, position] : enemyQuery)
        {
            DrawCircle(
                static_cast<int>(position.x),
                static_cast<int>(position.y),
                15.0F,
                RED
            );
        }
    }
};


}
