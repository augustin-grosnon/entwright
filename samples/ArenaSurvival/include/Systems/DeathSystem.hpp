#ifndef SYSTEMS_DEATHSYSTEM_HPP
#define SYSTEMS_DEATHSYSTEM_HPP

#include "Components/Enemy.hpp"
#include "Components/Pose.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Events/DeathEvent.hpp"
#include "Prefabs.hpp"
#include "Resources/Random.hpp"
#include "Resources/Run.hpp"

#include <raylib.h>
#include <raymath.h>

namespace ArenaSurvival
{

struct DeathSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        auto& run = context.resource<Run>();

        for (const auto& [entity] : context.events().read<DeathEvent>())
        {
            const auto* enemy = context.tryGet<Enemy>(entity);

            if (enemy == nullptr)
            {
                run.state = RunState::Over;

                continue;
            }

            ++run.kills;

            dropCoins(context, context.tryGet<Pose>(entity)->position, enemy->coins);

            context.commands().destroy(entity);
        }
    }

private:

    static auto dropCoins(
        ECS::SystemContext& context, Vector2 position, int count
    ) -> void
    {
        constexpr auto spread = 14.0F;

        auto& random = context.resource<Random>();

        for (auto index = 0; index < count; ++index)
        {
            const Vector2 offset{
                .x = random.between(-spread, spread), .y = random.between(-spread, spread)};

            spawnCoin(context, position + offset);
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_DEATHSYSTEM_HPP
