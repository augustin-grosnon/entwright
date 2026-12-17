#ifndef SYSTEMS_MOVEMENTSYSTEM_HPP
#define SYSTEMS_MOVEMENTSYSTEM_HPP

#include "Components/Pose.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"

#include <cmath>
#include <raymath.h>

namespace ArenaSurvival
{

struct MovementSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        for (auto [pose, velocity] : context.query<Pose, Velocity>().build())
        {
            pose.position += velocity.value * context.deltaTime();

            if (Vector2LengthSqr(velocity.value) > 0.0F)
            {
                pose.angle = std::atan2(velocity.value.y, velocity.value.x);
            }
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_MOVEMENTSYSTEM_HPP
