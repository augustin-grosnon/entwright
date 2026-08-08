#include "ECS/World.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <gtest/gtest.h>


namespace
{


struct ExecutionState
{
    int input = 0;

    int simulation = 0;

    int gameplay = 0;

    int presentation = 0;

    int cleanup = 0;

    float deltaTime = 0.0F;
};


struct InputSystem
{
    void operator()(
        ECS::SystemContext& context
    )
    {
        auto& state =
            context.commands();

        static_cast<void>(state);
    }
};


struct SimulationSystem
{
    void operator()(
        ECS::SystemContext& context
    )
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Simulation
        );

        EXPECT_FLOAT_EQ(
            context.deltaTime(),
            0.016F
        );
    }
};


struct GameplaySystem
{
    void operator()(
        ECS::SystemContext& context
    )
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Gameplay
        );
    }
};


}


TEST(
    SchedulerTest,
    RunsRegisteredSystems
)
{
    ECS::World world;


    world.scheduler()
        .add<SimulationSystem>(
            ECS::SystemPhase::Simulation
        )
        .add<GameplaySystem>(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );
}


TEST(
    SchedulerTest,
    SystemsAreExecutedByPhase
)
{
    ECS::World world;


    struct First
    {
        void operator()(
            ECS::SystemContext& context
        )
        {
            EXPECT_EQ(
                context.phase(),
                ECS::SystemPhase::Input
            );
        }
    };


    struct Second
    {
        void operator()(
            ECS::SystemContext& context
        )
        {
            EXPECT_EQ(
                context.phase(),
                ECS::SystemPhase::Gameplay
            );
        }
    };


    world.scheduler()
        .add<Second>(
            ECS::SystemPhase::Gameplay
        )
        .add<First>(
            ECS::SystemPhase::Input
        );


    world.update(
        0.016F
    );
}


TEST(
    SchedulerTest,
    PausedSystemsAreNotExecuted
)
{
    ECS::World world;


    world.scheduler()
        .add<SimulationSystem>(
            ECS::SystemPhase::Simulation
        );


    world.scheduler().pause<SimulationSystem>();


    world.update(
        0.016F
    );
}
