#ifndef SYSTEMS_ORBITSYSTEM_HPP
#define SYSTEMS_ORBITSYSTEM_HPP

#include "Components/Blade.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Resources/Run.hpp"

#include <iterator>
#include <raylib.h>
#include <raymath.h>

namespace ArenaSurvival
{

struct OrbitSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        constexpr auto radius = 72.0F;

        constexpr auto turnSpeed = 2.6F;

        const auto turn = context.resource<Run>().elapsed * turnSpeed;

        for (auto [entity, player, center] : context.query<Player, Pose>().includeEntity().build())
        {
            auto blades = context.query<Blade, Pose>().onlyChildOf(entity).build();

            const auto count = std::ranges::distance(blades);

            auto index = 0;

            for (auto [blade, pose] : blades)
            {
                pose.angle =
                    turn + (2.0F * PI * static_cast<float>(index) / static_cast<float>(count));

                pose.position =
                    center.position + Vector2Rotate({.x = radius, .y = 0.0F}, pose.angle);

                ++index;
            }
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_ORBITSYSTEM_HPP
