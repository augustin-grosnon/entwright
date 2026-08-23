#include "ECS/Entity/Entity.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>


namespace
{


struct Position
{
    float x = 0.0F;
};


struct Velocity
{
    float x = 0.0F;
};


struct ExecutionState
{
    std::vector<std::string> phases;

    bool sawVelocity = false;

    bool sawModifiedPosition = false;

    float deltaTime = 0.0F;
};


struct InputCommandSystem
{
    InputCommandSystem(
        ExecutionState& state,
        ECS::Entity entity
    )
        :
        state_(state),
        entity_(entity)
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        state_.phases.emplace_back(
            "Input"
        );


        context.commands().add(
            entity_,
            Velocity{10.0F}
        );
    }


private:

    ExecutionState& state_;

    ECS::Entity entity_;
};


struct SimulationQuerySystem
{
    explicit SimulationQuerySystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        state_.phases.emplace_back(
            "Simulation"
        );


        for (
            const auto [velocity] :
            context.query<Velocity>().build()
        )
        {
            static_cast<void>(velocity);

            state_.sawVelocity = true;
        }
    }


private:

    ExecutionState& state_;
};


struct SimulationModifySystem
{
    explicit SimulationModifySystem(
        ExecutionState& /*unused*/
    )
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        for (
            const auto [position] :
            context.query<Position>().build()
        )
        {
            position.x = 42.0F;
        }
    }

};


struct GameplayReadSystem
{
    explicit GameplayReadSystem(
        ExecutionState& state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        state_.phases.emplace_back(
            "Gameplay"
        );


        for (
            const auto [position] :
            context.query<Position>().build()
        )
        {
            if (position.x == 42.0F)
            {
                state_.sawModifiedPosition = true;
            }
        }
    }


private:

    ExecutionState& state_;
};


struct DestroySystem
{
    explicit DestroySystem(
        ECS::Entity entity
    )
        :
        entity_(entity)
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        context.commands().destroy(
            entity_
        );
    }


private:

    ECS::Entity entity_;
};


struct DeltaTimeSystem
{
    explicit DeltaTimeSystem(
        float& deltaTime
    )
        :
        deltaTime_(deltaTime)
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        deltaTime_ =
            context.deltaTime();
    }


private:

    float& deltaTime_;
};


struct InputPhaseSystem
{
    explicit InputPhaseSystem(
        std::vector<std::string>& phases
    )
        :
        phases_(phases)
    {
    }


    void operator()(
        ECS::SystemContext& /*unused*/
    )
    {
        phases_.emplace_back(
            "Input"
        );
    }


private:

    std::vector<std::string>& phases_;
};


struct SimulationPhaseSystem
{
    explicit SimulationPhaseSystem(
        std::vector<std::string>& phases
    )
        :
        phases_(phases)
    {
    }


    void operator()(
        ECS::SystemContext& /*unused*/
    )
    {
        phases_.emplace_back(
            "Simulation"
        );
    }


private:

    std::vector<std::string>& phases_;
};


struct GameplayPhaseSystem
{
    explicit GameplayPhaseSystem(
        std::vector<std::string>& phases
    )
        :
        phases_(phases)
    {
    }


    void operator()(
        ECS::SystemContext& /*unused*/
    )
    {
        phases_.emplace_back(
            "Gameplay"
        );
    }


private:

    std::vector<std::string>& phases_;
};


struct PresentationPhaseSystem
{
    explicit PresentationPhaseSystem(
        std::vector<std::string>& phases
    )
        :
        phases_(phases)
    {
    }


    void operator()(
        ECS::SystemContext& /*unused*/
    )
    {
        phases_.emplace_back(
            "Presentation"
        );
    }


private:

    std::vector<std::string>& phases_;
};


struct CleanupPhaseSystem
{
    explicit CleanupPhaseSystem(
        std::vector<std::string>& phases
    )
        :
        phases_(phases)
    {
    }


    void operator()(
        ECS::SystemContext& /*unused*/
    )
    {
        phases_.emplace_back(
            "Cleanup"
        );
    }


private:

    std::vector<std::string>& phases_;
};


}


TEST(
    WorldLifecycleTest,
    CommandsAreDeferredUntilCommit
)
{
    ECS::World world;

    ExecutionState state;

    const auto entity =
        world.create();


    world.scheduler()
        .add(
            InputCommandSystem{
                state,
                entity
            }
        )
        .at(
            ECS::SystemPhase::Input
        );


    EXPECT_FALSE(
        world.has<Velocity>(
            entity
        )
    );


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        world.has<Velocity>(
            entity
        )
    );
}


TEST(
    WorldLifecycleTest,
    CommandsBecomeVisibleInFollowingPhase
)
{
    ECS::World world;

    ExecutionState state;

    const auto entity =
        world.create();


    world.scheduler()
        .add(
            InputCommandSystem{
                state,
                entity
            }
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add(
            SimulationQuerySystem{
                state
            }
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        state.sawVelocity
    );
}


TEST(
    WorldLifecycleTest,
    ComponentModificationIsImmediate
)
{
    ECS::World world;

    ExecutionState state;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{}
    );


    world.scheduler()
        .add(
            SimulationModifySystem{
                state
            }
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler()
        .add(
            GameplayReadSystem{
                state
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        state.sawModifiedPosition
    );
}


TEST(
    WorldLifecycleTest,
    CommandsGeneratedDuringPhaseAreCommittedBeforeNextPhase
)
{
    ECS::World world;

    ExecutionState state;

    const auto entity =
        world.create();


    world.scheduler()
        .add(
            InputCommandSystem{
                state,
                entity
            }
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add(
            SimulationQuerySystem{
                state
            }
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.phases.size(),
        2
    );


    EXPECT_EQ(
        state.phases[0],
        "Input"
    );


    EXPECT_EQ(
        state.phases[1],
        "Simulation"
    );


    EXPECT_TRUE(
        state.sawVelocity
    );
}


TEST(
    WorldLifecycleTest,
    EntityDestructionIsCommittedBeforeNextPhase
)
{
    struct ObserveSystem
    {
        ObserveSystem(
            ECS::World& world,
            ECS::Entity entity,
            bool& valid
        )
            :
            world_(world),
            entity_(entity),
            valid_(valid)
        {
        }


        void operator()(
            ECS::SystemContext& /*unused*/
        )
        {
            valid_ =
                world_.isValid(
                    entity_
                );
        }


        ECS::World& world_;

        ECS::Entity entity_;

        bool& valid_;
    };


    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{}
    );


    bool validDuringGameplay = true;


    world.scheduler()
        .add(
            DestroySystem{
                entity
            }
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add(
            ObserveSystem{
                world,
                entity,
                validDuringGameplay
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_FALSE(
        validDuringGameplay
    );


    EXPECT_FALSE(
        world.isValid(
            entity
        )
    );


    EXPECT_FALSE(
        world.has<Position>(
            entity
        )
    );
}


TEST(
    WorldLifecycleTest,
    EmptyPhasesAreValid
)
{
    ECS::World world;


    EXPECT_NO_FATAL_FAILURE(
        world.update(
            0.016F
        )
    );
}


TEST(
    WorldLifecycleTest,
    DeltaTimeIsPassedToSystems
)
{
    ECS::World world;

    float deltaTime = 0.0F;


    world.scheduler()
        .add(
            DeltaTimeSystem{
                deltaTime
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.025F
    );


    EXPECT_FLOAT_EQ(
        deltaTime,
        0.025F
    );
}


TEST(
    WorldLifecycleTest,
    WorldExecutesPhasesInOrder
)
{
    ECS::World world;

    std::vector<std::string> phases;


    world.scheduler()
        .add(
            GameplayPhaseSystem{
                phases
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add(
            InputPhaseSystem{
                phases
            }
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add(
            PresentationPhaseSystem{
                phases
            }
        )
        .at(
            ECS::SystemPhase::Presentation
        );


    world.scheduler()
        .add(
            SimulationPhaseSystem{
                phases
            }
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler()
        .add(
            CleanupPhaseSystem{
                phases
            }
        )
        .at(
            ECS::SystemPhase::Cleanup
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        phases.size(),
        5
    );


    EXPECT_EQ(
        phases[0],
        "Input"
    );


    EXPECT_EQ(
        phases[1],
        "Simulation"
    );


    EXPECT_EQ(
        phases[2],
        "Gameplay"
    );


    EXPECT_EQ(
        phases[3],
        "Presentation"
    );


    EXPECT_EQ(
        phases[4],
        "Cleanup"
    );
}
