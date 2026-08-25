#pragma once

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
        auto query =
            context.query<Player, Position>()
                .build();

        for (auto [player, position] : query)
        {
            DrawCircle(
                static_cast<int>(position.x),
                static_cast<int>(position.y),
                20.0F,
                BLUE
            );
        }
    }
};


}
