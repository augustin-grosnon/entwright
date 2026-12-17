#include "Game.hpp"

#include "Components/Body.hpp"
#include "Components/Health.hpp"
#include "Components/Player.hpp"
#include "Components/Pose.hpp"
#include "Components/Sprite.hpp"
#include "Components/Thrower.hpp"
#include "Components/Velocity.hpp"
#include "ECS/Entity/EntityRef.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "Resources/Arena.hpp"
#include "Resources/Layers.hpp"
#include "Resources/Random.hpp"
#include "Resources/Run.hpp"
#include "Systems/ChaseSystem.hpp"
#include "Systems/CoinSystem.hpp"
#include "Systems/CollisionSystem.hpp"
#include "Systems/CrowdSystem.hpp"
#include "Systems/DamageSystem.hpp"
#include "Systems/DeathSystem.hpp"
#include "Systems/ExpirySystem.hpp"
#include "Systems/HudSystem.hpp"
#include "Systems/MovementSystem.hpp"
#include "Systems/OrbitSystem.hpp"
#include "Systems/PlayerMovementSystem.hpp"
#include "Systems/RenderSystem.hpp"
#include "Systems/SpawnSystem.hpp"
#include "Systems/ThrowSystem.hpp"
#include "Systems/UpgradeSystem.hpp"

namespace ArenaSurvival
{

Game::Game()
{
    world_.addResource(Run{});

    world_.addResource(Random{});

    world_.addResource(
        Layers{.ground = world_.layers().create("Ground"), .air = world_.layers().create("Air")}
    );

    createPlayer();

    registerSystems();
}

auto Game::update(
    float deltaTime
) -> void
{
    auto& run = world_.resource<Run>();

    const auto step = run.state == RunState::Fighting ? deltaTime : 0.0F;

    run.elapsed += step;

    world_.update(step);
}

auto Game::isOver() const -> bool
{
    return world_.resource<Run>().state == RunState::Over;
}

auto Game::createPlayer() -> void
{
    world_.getEntityRef(world_.create())
        .add(Player{})
        .add(Sprite::Gladiator)
        .add(Pose{.position = Arena::center})
        .add(Velocity{})
        .add(Body{.radius = 18.0F})
        .add(Health{.recoveryTime = 0.6F})
        .add(Thrower{});
}

auto Game::registerSystems() -> void
{
    using enum ECS::SystemPhase;

    auto& scheduler = world_.scheduler();

    scheduler.add<PlayerMovementSystem>().at(Input);
    scheduler.add<UpgradeSystem>().at(Input);

    scheduler.add<SpawnSystem>().at(Simulation);
    scheduler.add<ChaseSystem>().at(Simulation);
    scheduler.add<MovementSystem>().at(Simulation).after<ChaseSystem>();
    scheduler.add<CrowdSystem>().at(Simulation).after<MovementSystem>();
    scheduler.add<OrbitSystem>().at(Simulation).after<CrowdSystem>();

    scheduler.add<ThrowSystem>().at(Gameplay);
    scheduler.add<CollisionSystem>().at(Gameplay);
    scheduler.add<DamageSystem>().at(Gameplay).after<CollisionSystem>();
    scheduler.add<DeathSystem>().at(Gameplay).after<DamageSystem>();
    scheduler.add<CoinSystem>().at(Gameplay);

    scheduler.add<RenderSystem>().at(Presentation);
    scheduler.add<HudSystem>().at(Presentation).after<RenderSystem>();

    scheduler.add<ExpirySystem>().at(Cleanup);
}

} // namespace ArenaSurvival
