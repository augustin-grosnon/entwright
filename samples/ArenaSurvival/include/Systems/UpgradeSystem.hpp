#ifndef SYSTEMS_UPGRADESYSTEM_HPP
#define SYSTEMS_UPGRADESYSTEM_HPP

#include "Components/Health.hpp"
#include "Components/Player.hpp"
#include "Components/Thrower.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Prefabs.hpp"
#include "Resources/Run.hpp"

#include <raylib.h>

namespace ArenaSurvival
{

struct UpgradeSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        auto& run = context.resource<Run>();

        if (run.state != RunState::Upgrading)
        {
            return;
        }

        for (auto [entity, player, health, thrower] :
             context.query<Player, Health, Thrower>().includeEntity().build())
        {
            if (IsKeyPressed(KEY_ONE))
            {
                spawnBlade(context, entity);
            }
            else if (IsKeyPressed(KEY_TWO))
            {
                thrower.interval *= 0.8F;
            }
            else if (IsKeyPressed(KEY_THREE))
            {
                health.maximum += 25;
                health.current = health.maximum;
            }
            else
            {
                return;
            }

            run.state = RunState::Fighting;
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_UPGRADESYSTEM_HPP
