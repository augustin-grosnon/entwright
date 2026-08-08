#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>


namespace
{


struct ExecutionState
{
    std::vector<std::string> order;

    float deltaTime = 0.0F;
};


struct InputSystem
{
    explicit InputSystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Input
        );


        EXPECT_FLOAT_EQ(
            context.deltaTime(),
            0.016F
        );


        state_.order.emplace_back(
            "Input"
        );
    }


    ExecutionState& state_;
};


struct SimulationSystem
{
    explicit SimulationSystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Simulation
        );


        state_.order.emplace_back(
            "Simulation"
        );
    }


    ExecutionState& state_;
};


struct FirstGameplaySystem
{
    explicit FirstGameplaySystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Gameplay
        );


        state_.order.emplace_back(
            "First"
        );
    }


    ExecutionState& state_;
};


struct SecondGameplaySystem
{
    explicit SecondGameplaySystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Gameplay
        );


        state_.order.emplace_back(
            "Second"
        );
    }


    ExecutionState& state_;
};


struct ThirdGameplaySystem
{
    explicit ThirdGameplaySystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Gameplay
        );


        state_.order.emplace_back(
            "Third"
        );
    }


    ExecutionState& state_;
};


struct PresentationSystem
{
    explicit PresentationSystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Presentation
        );


        state_.order.emplace_back(
            "Presentation"
        );
    }


    ExecutionState& state_;
};


struct GameplaySystem
{
    explicit GameplaySystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }

    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        EXPECT_EQ(
            context.phase(),
            ECS::SystemPhase::Gameplay
        );

        state_.order.emplace_back(
            "Gameplay"
        );
    }

    ExecutionState& state_;
};


}


TEST(
    SchedulerTest,
    RegistersSystems
)
{
    ECS::World world;


    ExecutionState state;


    world.scheduler()
        .add<InputSystem>(
            state
        );


    EXPECT_EQ(
        world.scheduler().size(),
        1
    );
}


TEST(
    SchedulerTest,
    DuplicateRegistrationDoesNotAddSystem
)
{
    ECS::World world;


    ExecutionState state;


    world.scheduler()
        .add<InputSystem>(
            state
        );


    world.scheduler()
        .add<InputSystem>(
            state
        );


    EXPECT_EQ(
        world.scheduler().size(),
        1
    );
}


TEST(
    SchedulerTest,
    ExecutesSystemInAssignedPhase
)
{
    ECS::World world;


    ExecutionState state;


    world.scheduler()
        .add<SimulationSystem>(
            state
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        1
    );


    EXPECT_EQ(
        state.order[0],
        "Simulation"
    );
}


TEST(
    SchedulerTest,
    ExecutesSystemsByPhase
)
{
    ECS::World world;


    ExecutionState state;


    world.scheduler()
        .add<PresentationSystem>(
            state
        )
        .at(
            ECS::SystemPhase::Presentation
        );


    world.scheduler()
        .add<InputSystem>(
            state
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add<SimulationSystem>(
            state
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        3
    );


    EXPECT_EQ(
        state.order[0],
        "Input"
    );


    EXPECT_EQ(
        state.order[1],
        "Simulation"
    );


    EXPECT_EQ(
        state.order[2],
        "Presentation"
    );
}


TEST(
    SchedulerTest,
    PreservesRegistrationOrder
)
{
    ECS::World world;


    ExecutionState state;


    world.scheduler()
        .add<ThirdGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add<FirstGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add<SecondGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        3
    );


    EXPECT_EQ(
        state.order[0],
        "Third"
    );


    EXPECT_EQ(
        state.order[1],
        "First"
    );


    EXPECT_EQ(
        state.order[2],
        "Second"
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
        .add<SecondGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<FirstGameplaySystem>();


    world.scheduler()
        .add<FirstGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        2
    );


    EXPECT_EQ(
        state.order[0],
        "First"
    );


    EXPECT_EQ(
        state.order[1],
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
        .add<FirstGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .before<SecondGameplaySystem>();


    world.scheduler()
        .add<SecondGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        2
    );


    EXPECT_EQ(
        state.order[0],
        "First"
    );


    EXPECT_EQ(
        state.order[1],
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
        .add<ThirdGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<SecondGameplaySystem>();


    world.scheduler()
        .add<SecondGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        )
        .after<FirstGameplaySystem>();


    world.scheduler()
        .add<FirstGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        3
    );


    EXPECT_EQ(
        state.order[0],
        "First"
    );


    EXPECT_EQ(
        state.order[1],
        "Second"
    );


    EXPECT_EQ(
        state.order[2],
        "Third"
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
        .add<GameplaySystem>(
            state
        );


    world.scheduler().pause<GameplaySystem>();


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        state.order.empty()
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
        .add<GameplaySystem>(
            state
        );


    world.scheduler().pause<GameplaySystem>();


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        state.order.empty()
    );


    world.scheduler().resume<GameplaySystem>();


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        1
    );


    EXPECT_EQ(
        state.order[0],
        "Gameplay"
    );
}


TEST(
    SchedulerTest,
    DuplicateDependencyIsHarmless
)
{
    ECS::World world;


    ExecutionState state;


    auto registration =
        world.scheduler()
            .add<SecondGameplaySystem>(
                state
            )
            .at(
                ECS::SystemPhase::Gameplay
            );


    registration.after<
        FirstGameplaySystem
    >();


    registration.after<
        FirstGameplaySystem
    >();


    world.scheduler()
        .add<FirstGameplaySystem>(
            state
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.order.size(),
        2
    );


    EXPECT_EQ(
        state.order[0],
        "First"
    );


    EXPECT_EQ(
        state.order[1],
        "Second"
    );
}


TEST(
    SchedulerTest,
    DeltaTimeIsPassedToSystems
)
{
    ECS::World world;


    struct DeltaTimeSystem
    {
        float* result;


        auto operator()(
            ECS::SystemContext& context
        ) const -> void
        {
            *result =
                context.deltaTime();
        }
    };


    float deltaTime = 0.0F;


    world.scheduler()
        .add<DeltaTimeSystem>(
            &deltaTime
        );


    world.update(
        0.032F
    );


    EXPECT_FLOAT_EQ(
        deltaTime,
        0.032F
    );
}
