#ifndef SYSTEMS_PLAYERINPUTSYSTEM_HPP
#define SYSTEMS_PLAYERINPUTSYSTEM_HPP

#include "Components/Player.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"

#include <raylib.h>

namespace ArenaSurvival
{

struct PlayerInputSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        const auto speed = 250.0F;

        auto query = context.query<Player, Velocity>().build();

        for (auto [player, velocity] : query)
        {
            velocity.x = 0.0F;
            velocity.y = 0.0F;

            if (IsKeyDown(KEY_W))
            {
                velocity.y -= speed;
            }

            if (IsKeyDown(KEY_S))
            {
                velocity.y += speed;
            }

            if (IsKeyDown(KEY_A))
            {
                velocity.x -= speed;
            }

            if (IsKeyDown(KEY_D))
            {
                velocity.x += speed;
            }
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_PLAYERINPUTSYSTEM_HPP
