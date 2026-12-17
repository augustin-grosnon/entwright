#ifndef SYSTEMS_THROWSYSTEM_HPP
#define SYSTEMS_THROWSYSTEM_HPP

#include "Components/Enemy.hpp"
#include "Components/Pose.hpp"
#include "Components/Thrower.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Prefabs.hpp"

#include <limits>
#include <optional>
#include <raymath.h>

namespace ArenaSurvival
{

struct ThrowSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        for (auto [thrower, pose] : context.query<Thrower, Pose>().build())
        {
            thrower.cooldown -= context.deltaTime();

            if (thrower.cooldown > 0.0F)
            {
                continue;
            }

            const auto target = nearestEnemy(context, pose.position);

            if (!target.has_value())
            {
                continue;
            }

            thrower.cooldown = thrower.interval;

            spawnJavelin(context, pose.position, Vector2Normalize(*target - pose.position));
        }
    }

private:

    static auto nearestEnemy(
        ECS::SystemContext& context, Vector2 origin
    ) -> std::optional<Vector2>
    {
        std::optional<Vector2> nearest;

        auto shortest = std::numeric_limits<float>::max();

        for (auto [enemy, pose] : context.query<Enemy, Pose>().build())
        {
            const auto distance = Vector2DistanceSqr(origin, pose.position);

            if (distance < shortest)
            {
                shortest = distance;

                nearest = pose.position;
            }
        }

        return nearest;
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_THROWSYSTEM_HPP
