#ifndef SYSTEMS_DAMAGESYSTEM_HPP
#define SYSTEMS_DAMAGESYSTEM_HPP

#include "Components/Health.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "Components/Recovery.hpp"
#include "Drawing.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Events/DamageEvent.hpp"
#include "Events/DeathEvent.hpp"
#include "Prefabs.hpp"

#include <algorithm>
#include <raylib.h>

namespace ArenaSurvival
{

struct DamageSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        for (const auto& [target, amount] : context.events().read<DamageEvent>())
        {
            auto* health = context.tryGet<Health>(target);

            const auto* pose = context.tryGet<Pose>(target);

            if (health == nullptr || pose == nullptr || health->current <= 0)
            {
                continue;
            }

            health->current = std::max(0, health->current - amount);

            const auto isPlayer = context.tryGet<Player>(target) != nullptr;

            spawnNumber(
                context, pose->position, -amount, isPlayer ? Palette::Danger : Palette::Ivory
            );

            if (health->current == 0)
            {
                context.events().emit(DeathEvent{.entity = target});

                continue;
            }

            context.commands().add(target, Recovery{.remaining = health->recoveryTime});
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_DAMAGESYSTEM_HPP
