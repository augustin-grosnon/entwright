#ifndef SYSTEMS_COINSYSTEM_HPP
#define SYSTEMS_COINSYSTEM_HPP

#include "Components/Coin.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "Drawing.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Prefabs.hpp"
#include "Resources/Run.hpp"

#include <raylib.h>
#include <raymath.h>

namespace ArenaSurvival
{

struct CoinSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        constexpr auto pullRadius = 110.0F;

        constexpr auto pickupRadius = 22.0F;

        constexpr auto pullSpeed = 420.0F;

        for (auto [player, target] : context.query<Player, Pose>().build())
        {
            for (auto [entity, coin, pose] : context.query<Coin, Pose>().includeEntity().build())
            {
                const auto distance = Vector2Distance(pose.position, target.position);

                if (distance < pickupRadius)
                {
                    context.commands().destroy(entity);

                    spawnNumber(context, pose.position, 1, Palette::Coin);

                    collect(context.resource<Run>());
                }
                else if (distance < pullRadius)
                {
                    pose.position = Vector2MoveTowards(
                        pose.position, target.position, pullSpeed * context.deltaTime()
                    );
                }
            }
        }
    }

private:

    static auto collect(
        Run& run
    ) -> void
    {
        ++run.coins;

        if (run.state != RunState::Fighting || run.coins < run.upgradeCost)
        {
            return;
        }

        run.coins -= run.upgradeCost;

        run.upgradeCost += 4;

        run.state = RunState::Upgrading;
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_COINSYSTEM_HPP
