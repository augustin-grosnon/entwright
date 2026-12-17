#include "Components/Player.hpp"
#include "Components/Position.hpp"
#include "Components/Velocity.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"
#include "Systems/EnemyMovementSystem.hpp"
#include "Systems/EnemySpawnSystem.hpp"
#include "Systems/MovementSystem.hpp"
#include "Systems/PlayerInputSystem.hpp"
#include "Systems/RenderSystem.hpp"

#include <cstdio>
#include <exception>
#include <raylib.h>

namespace
{

auto run() -> void
{
    InitWindow(1280, 720, "Arena Survival");

    SetTargetFPS(60);

    ECS::World world;

    const auto player = world.create();

    world.add(player, ArenaSurvival::Player{});

    world.add(player, ArenaSurvival::Position{.x = 640.0F, .y = 360.0F});

    world.add(player, ArenaSurvival::Velocity{});

    world.scheduler().add<ArenaSurvival::PlayerInputSystem>().at(ECS::SystemPhase::Input);

    world.scheduler().add<ArenaSurvival::EnemyMovementSystem>().at(ECS::SystemPhase::Simulation);

    world.scheduler().add<ArenaSurvival::MovementSystem>().at(ECS::SystemPhase::Simulation);

    world.scheduler().add<ArenaSurvival::EnemySpawnSystem>().at(ECS::SystemPhase::Gameplay);

    world.scheduler().add<ArenaSurvival::RenderSystem>().at(ECS::SystemPhase::Presentation);

    while (!WindowShouldClose())
    {
        const auto deltaTime = GetFrameTime();

        BeginDrawing();

        ClearBackground(RAYWHITE);

        world.update(deltaTime);

        EndDrawing();
    }

    CloseWindow();
}

} // namespace

auto main() -> int
{
    try
    {
        run();
    }
    catch (const std::exception& exception)
    {
        static_cast<void>(std::fputs(exception.what(), stderr));

        return 1;
    }

    return 0;
}
