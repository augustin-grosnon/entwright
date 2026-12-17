#ifndef SYSTEMS_CHASESYSTEM_HPP
#define SYSTEMS_CHASESYSTEM_HPP

#include "Components/Chaser.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"

#include <raymath.h>

namespace ArenaSurvival
{

struct ChaseSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        for (auto [player, target] : context.query<Player, Pose>().build())
        {
            for (auto [chaser, pose, velocity] : context.query<Chaser, Pose, Velocity>().build())
            {
                velocity.value = Vector2Normalize(target.position - pose.position) * chaser.speed;
            }
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_CHASESYSTEM_HPP
