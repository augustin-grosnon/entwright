#include "ECS/System/SystemPhase.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/World/World.hpp"

#include "Components/Player.hpp"
#include "Components/Position.hpp"
#include "Components/Velocity.hpp"
#include "Systems/InputSystem.hpp"
#include "Systems/MovementSystem.hpp"
#include "Systems/RenderSystem.hpp"

#include <raylib.h>


auto main() -> int
{
    InitWindow(
        1280,
        720,
        "Arena Survival"
    );

    SetTargetFPS(
        60
    );


    ECS::World world;


    const auto player =
        world.create();

    world.add(
        player,
        ArenaSurvival::Player{}
    );

    world.add(
        player,
        ArenaSurvival::Position{
            .x = 640.0F,
            .y = 360.0F
        }
    );

    world.add(
        player,
        ArenaSurvival::Velocity{}
    );


    world.scheduler().add<
        ArenaSurvival::InputSystem
    >().at(
        ECS::SystemPhase::Input
    );


    world.scheduler().add<
        ArenaSurvival::MovementSystem
    >().at(
        ECS::SystemPhase::Simulation
    );


    world.scheduler().add<
        ArenaSurvival::RenderSystem
    >().at(
        ECS::SystemPhase::Presentation
    );


    while (!WindowShouldClose())
    {
        const auto deltaTime =
            GetFrameTime();

        BeginDrawing();

        ClearBackground(
            RAYWHITE
        );

        world.update(
            deltaTime
        );

        EndDrawing();
    }


    CloseWindow();

    return 0;
}
