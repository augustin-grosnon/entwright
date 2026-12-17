#ifndef SYSTEMS_COLLISIONSYSTEM_HPP
#define SYSTEMS_COLLISIONSYSTEM_HPP

#include "Components/Attack.hpp"
#include "Components/Blade.hpp"
#include "Components/Body.hpp"
#include "Components/Enemy.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "Components/Recovery.hpp"
#include "ECS/System/SystemContext.hpp"
#include "Events/DamageEvent.hpp"

#include <raylib.h>

namespace ArenaSurvival
{

struct CollisionSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        hitEnemies(context);

        hitPlayer(context);
    }

private:

    static auto hitEnemies(
        ECS::SystemContext& context
    ) -> void
    {
        auto weapons = context.query<Attack, Pose, Body>()
                           .exclude<Enemy>()
                           .includeEntity()
                           .optional<Blade>()
                           .build();

        auto enemies =
            context.query<Enemy, Pose, Body>().exclude<Recovery>().includeEntity().build();

        for (auto [target, enemy, pose, body] : enemies)
        {
            for (auto [weapon, attack, weaponPose, weaponBody, blade] : weapons)
            {
                if (!CheckCollisionCircles(
                        weaponPose.position, weaponBody.radius, pose.position, body.radius
                    ))
                {
                    continue;
                }

                context.events().emit(DamageEvent{.target = target, .amount = attack.damage});

                if (blade == nullptr)
                {
                    context.commands().destroy(weapon);
                }

                break;
            }
        }
    }

    static auto hitPlayer(
        ECS::SystemContext& context
    ) -> void
    {
        auto players =
            context.query<Player, Pose, Body>().exclude<Recovery>().includeEntity().build();

        auto enemies = context.query<Enemy, Attack, Pose, Body>().build();

        for (auto [target, player, playerPose, playerBody] : players)
        {
            for (auto [enemy, attack, pose, body] : enemies)
            {
                if (CheckCollisionCircles(
                        playerPose.position, playerBody.radius, pose.position, body.radius
                    ))
                {
                    context.events().emit(DamageEvent{.target = target, .amount = attack.damage});

                    break;
                }
            }
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_COLLISIONSYSTEM_HPP
