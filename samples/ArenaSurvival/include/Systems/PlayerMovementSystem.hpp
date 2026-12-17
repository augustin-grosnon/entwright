#ifndef SYSTEMS_PLAYERMOVEMENTSYSTEM_HPP
#define SYSTEMS_PLAYERMOVEMENTSYSTEM_HPP

#include "Components/Player.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"

#include <raylib.h>
#include <raymath.h>

namespace ArenaSurvival
{

struct PlayerMovementSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        const Vector2 direction{
            .x = axis(KEY_A, KEY_LEFT, KEY_D, KEY_RIGHT),
            .y = axis(KEY_W, KEY_UP, KEY_S, KEY_DOWN),
        };

        for (auto [player, velocity] : context.query<Player, Velocity>().build())
        {
            velocity.value = Vector2Normalize(direction) * player.speed;
        }
    }

private:

    static auto axis(
        int negative, int negativeArrow, int positive, int positiveArrow
    ) -> float
    {
        const auto backward = IsKeyDown(negative) || IsKeyDown(negativeArrow);

        const auto forward = IsKeyDown(positive) || IsKeyDown(positiveArrow);

        return static_cast<float>(forward) - static_cast<float>(backward);
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_PLAYERMOVEMENTSYSTEM_HPP
