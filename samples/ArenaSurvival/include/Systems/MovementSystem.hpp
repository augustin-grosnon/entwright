#ifndef SYSTEMS_MOVEMENTSYSTEM_HPP
#define SYSTEMS_MOVEMENTSYSTEM_HPP

#include "Components/Position.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/SystemContext.hpp"

namespace ArenaSurvival
{

struct MovementSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        const auto deltaTime = context.deltaTime();

        auto query = context.query<Position, Velocity>().build();

        for (auto [position, velocity] : query)
        {
            position.x += velocity.x * deltaTime;

            position.y += velocity.y * deltaTime;
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_MOVEMENTSYSTEM_HPP
