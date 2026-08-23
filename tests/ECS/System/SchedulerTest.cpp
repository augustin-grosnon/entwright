#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>


namespace
{


struct ExecutionState
{
    std::vector<std::string> executionOrder;

    int inputExecutions = 0;

    int simulationExecutions = 0;

    int gameplayExecutions = 0;

    int presentationExecutions = 0;

    int cleanupExecutions = 0;

    float deltaTime = 0.0F;
};


struct InputSystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        ++state->inputExecutions;

        state->deltaTime =
            context.deltaTime();

        state->executionOrder.emplace_back(
            "Input"
        );

        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Input
        );
    }
};


struct SimulationSystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        ++state->simulationExecutions;

        state->deltaTime =
            context.deltaTime();

        state->executionOrder.emplace_back(
            "Simulation"
        );

        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Simulation
        );
    }
};


struct GameplaySystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        ++state->gameplayExecutions;

        state->deltaTime =
            context.deltaTime();

        state->executionOrder.emplace_back(
            "Gameplay"
        );

        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Gameplay
        );
    }
};


struct PresentationSystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        ++state->presentationExecutions;

        state->deltaTime =
            context.deltaTime();

        state->executionOrder.emplace_back(
            "Presentation"
        );

        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Presentation
        );
    }
};


struct CleanupSystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        ++state->cleanupExecutions;

        state->deltaTime =
            context.deltaTime();

        state->executionOrder.emplace_back(
            "Cleanup"
        );

        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Cleanup
        );
    }
};


struct FirstGameplaySystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& /*unused*/
    ) const
    {
        state->executionOrder.emplace_back(
            "First"
        );
    }
};


struct SecondGameplaySystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& /*unused*/
    ) const
    {
        state->executionOrder.emplace_back(
            "Second"
        );
    }
};


struct ThirdGameplaySystem
{
    ExecutionState* state = nullptr;


    void operator()(
        ECS::SystemContext& /*unused*/
    ) const
    {
        state->executionOrder.emplace_back(
            "Third"
        );
    }
};


struct StatefulSystem
{
    int executions = 0;


    void operator()(
        ECS::SystemContext& /*unused*/
    )
    {
        ++executions;
    }
};


struct ConfiguredSystem
{
    int* value = nullptr;


    void operator()(
        ECS::SystemContext& /*unused*/
    ) const
    {
        ++*value;
    }
};


}


TEST(
    SchedulerTest,
    RunsRegisteredSystems
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            InputSystem{&state}
        )
        .at(
            ECS::SystemPhase::Input
        );

    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );

    world.scheduler()
        .add(
            GameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );

    world.scheduler()
        .add(
            PresentationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Presentation
        );

    world.scheduler()
        .add(
            CleanupSystem{&state}
        )
        .at(
            ECS::SystemPhase::Cleanup
        );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.inputExecutions,
        1
    );

    EXPECT_EQ(
        state.simulationExecutions,
        1
    );

    EXPECT_EQ(
        state.gameplayExecutions,
        1
    );

    EXPECT_EQ(
        state.presentationExecutions,
        1
    );

    EXPECT_EQ(
        state.cleanupExecutions,
        1
    );
}


TEST(
    SchedulerTest,
    SystemsAreExecutedByPhase
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            GameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );

    world.scheduler()
        .add(
            InputSystem{&state}
        )
        .at(
            ECS::SystemPhase::Input
        );

    world.scheduler()
        .add(
            CleanupSystem{&state}
        )
        .at(
            ECS::SystemPhase::Cleanup
        );

    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );

    world.scheduler()
        .add(
            PresentationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Presentation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.executionOrder.size(),
        5
    );

    EXPECT_EQ(
        state.executionOrder[0],
        "Input"
    );

    EXPECT_EQ(
        state.executionOrder[1],
        "Simulation"
    );

    EXPECT_EQ(
        state.executionOrder[2],
        "Gameplay"
    );

    EXPECT_EQ(
        state.executionOrder[3],
        "Presentation"
    );

    EXPECT_EQ(
        state.executionOrder[4],
        "Cleanup"
    );
}


TEST(
    SchedulerTest,
    DeltaTimeIsPassedToSystems
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    EXPECT_FLOAT_EQ(
        state.deltaTime,
        0.016F
    );
}


TEST(
    SchedulerTest,
    PausedSystemsAreNotExecuted
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler().pause<SimulationSystem>();


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.simulationExecutions,
        0
    );
}


TEST(
    SchedulerTest,
    ResumedSystemsExecuteAgain
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler().pause<SimulationSystem>();


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.simulationExecutions,
        0
    );


    world.scheduler().resume<SimulationSystem>();


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.simulationExecutions,
        1
    );
}


TEST(
    SchedulerTest,
    StatefulSystemKeepsItsState
)
{
    ECS::World world;

    auto registration =
        world.scheduler().add(
            StatefulSystem{}
        );


    registration.at(
        ECS::SystemPhase::Gameplay
    );


    world.update(
        0.016F
    );

    world.update(
        0.016F
    );


    auto* system =
        world.scheduler().get<StatefulSystem>();


    ASSERT_NE(
        system,
        nullptr
    );

    EXPECT_EQ(
        system->executions,
        2
    );
}


TEST(
    SchedulerTest,
    ConfiguredSystemKeepsConfiguration
)
{
    ECS::World world;

    int value = 0;


    world.scheduler()
        .add(
            ConfiguredSystem{
                .value = &value
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );

    world.update(
        0.016F
    );


    EXPECT_EQ(
        value,
        2
    );
}


TEST(
    SchedulerTest,
    DuplicateRegistrationDoesNotCreateAnotherSystem
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );

    world.scheduler()
        .add(
            SimulationSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    EXPECT_EQ(
        world.scheduler().size(),
        1
    );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.simulationExecutions,
        1
    );
}


TEST(
    SchedulerTest,
    ExecutesAfterDependency
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            FirstGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add(
            SecondGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<FirstGameplaySystem>();


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.executionOrder.size(),
        2
    );

    EXPECT_EQ(
        state.executionOrder[0],
        "First"
    );

    EXPECT_EQ(
        state.executionOrder[1],
        "Second"
    );
}


TEST(
    SchedulerTest,
    ExecutesBeforeDependency
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            SecondGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add(
            FirstGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .before<SecondGameplaySystem>();


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.executionOrder.size(),
        2
    );

    EXPECT_EQ(
        state.executionOrder[0],
        "First"
    );

    EXPECT_EQ(
        state.executionOrder[1],
        "Second"
    );
}


TEST(
    SchedulerTest,
    ExecutesTransitiveDependencies
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            FirstGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add(
            SecondGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<FirstGameplaySystem>();


    world.scheduler()
        .add(
            ThirdGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<SecondGameplaySystem>();


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.executionOrder.size(),
        3
    );

    EXPECT_EQ(
        state.executionOrder[0],
        "First"
    );

    EXPECT_EQ(
        state.executionOrder[1],
        "Second"
    );

    EXPECT_EQ(
        state.executionOrder[2],
        "Third"
    );
}


TEST(
    SchedulerTest,
    DuplicateDependencyIsHarmless
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            FirstGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add(
            SecondGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<FirstGameplaySystem>()
        .after<FirstGameplaySystem>();


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.executionOrder.size(),
        2
    );

    EXPECT_EQ(
        state.executionOrder[0],
        "First"
    );

    EXPECT_EQ(
        state.executionOrder[1],
        "Second"
    );
}


TEST(
    SchedulerTest,
    DependencyOrderingOverridesRegistrationOrder
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add(
            SecondGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add(
            FirstGameplaySystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .before<SecondGameplaySystem>();


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.executionOrder.size(),
        2
    );

    EXPECT_EQ(
        state.executionOrder[0],
        "First"
    );

    EXPECT_EQ(
        state.executionOrder[1],
        "Second"
    );
}
