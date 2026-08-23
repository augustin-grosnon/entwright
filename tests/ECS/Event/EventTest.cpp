#include "ECS/Event/EventBus.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>


namespace
{


struct DamageEvent
{
    int entity = 0; // * we should probably later put an entity ID here instead, if possible

    int amount = 0;
};


struct SpawnEvent
{
    int entity = 0;
};


struct ExecutionState
{
    std::vector<int> damageAmounts;

    std::vector<std::string> phases;

    int spawnEvents = 0;
};


struct DamageEmitterSystem
{
    explicit DamageEmitterSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    )
    {
        context.events().emit(
            DamageEvent{
                .entity = 1,
                .amount = 25
            }
        );

        static_cast<void>(state_);
    }


    ExecutionState* state_;
};


struct DamageReaderSystem
{
    explicit DamageReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        for (const auto& event :
             context.events().read<DamageEvent>())
        {
            state_->damageAmounts.emplace_back(
                event.amount
            );
        }
    }


    ExecutionState* state_;
};


struct FirstDamageReaderSystem
{
    explicit FirstDamageReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        state_->damageAmounts.emplace_back(
            static_cast<int>(
                context.events().size<DamageEvent>()
            )
        );
    }


    ExecutionState* state_;
};


struct SecondDamageReaderSystem
{
    explicit SecondDamageReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        for (const auto& event :
             context.events().read<DamageEvent>())
        {
            state_->damageAmounts.emplace_back(
                event.amount
            );
        }
    }


    ExecutionState* state_;
};


struct InputEmitterSystem
{
    explicit InputEmitterSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        context.events().emit(
            DamageEvent{
                .entity = 1,
                .amount = 10
            }
        );

        state_->phases.emplace_back(
            "Input"
        );
    }


    ExecutionState* state_;
};


struct SimulationReaderSystem
{
    explicit SimulationReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        if (!context.events().read<DamageEvent>().empty())
        {
            state_->phases.emplace_back(
                "Simulation"
            );
        }
    }


    ExecutionState* state_;
};


struct GameplayReaderSystem
{
    explicit GameplayReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        if (!context.events().read<DamageEvent>().empty())
        {
            state_->phases.emplace_back(
                "Gameplay"
            );
        }
    }


    ExecutionState* state_;
};


struct PresentationReaderSystem
{
    explicit PresentationReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        if (!context.events().read<DamageEvent>().empty())
        {
            state_->phases.emplace_back(
                "Presentation"
            );
        }
    }


    ExecutionState* state_;
};


struct CleanupEmitterSystem
{
    void operator()(
        ECS::SystemContext& context
    )
    {
        context.events().emit(
            SpawnEvent{
                .entity = 5
            }
        );
    }
};


struct GameplayEmitterSystem
{
    void operator()(
        ECS::SystemContext& context
    )
    {
        context.events().emit(
            SpawnEvent{
                .entity = 5
            }
        );
    }
};


struct SimulationSpawnReaderSystem
{
    explicit SimulationSpawnReaderSystem(
        ExecutionState* state
    )
        :
        state_(state)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        state_->spawnEvents =
            static_cast<int>(
                context.events().size<SpawnEvent>()
            );
    }


    ExecutionState* state_;
};


}


TEST(
    EventTest,
    EmitsAndReadsEvent
)
{
    ECS::World world;

    DamageEvent event{
        .entity = 42,
        .amount = 100
    };


    struct Emitter
    {
        DamageEvent event;


        void operator()(
            ECS::SystemContext& context
        ) const
        {
            context.events().emit(
                event
            );
        }
    };


    world.scheduler()
        .add(
            Emitter{event}
        )
        .at(
            ECS::SystemPhase::Input
        );


    ExecutionState state;


    world.scheduler()
        .add(
            DamageReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.damageAmounts.size(),
        1
    );

    EXPECT_EQ(
        state.damageAmounts[0],
        100
    );
}


TEST(
    EventTest,
    MultipleEventsPreserveOrder
)
{
    ECS::World world;


    struct Emitter
    {
        void operator()(
            ECS::SystemContext& context
        )
        {
            context.events().emit(
                DamageEvent{
                    .entity = 1,
                    .amount = 10
                }
            );

            context.events().emit(
                DamageEvent{
                    .entity = 2,
                    .amount = 20
                }
            );

            context.events().emit(
                DamageEvent{
                    .entity = 3,
                    .amount = 30
                }
            );
        }
    };


    ExecutionState state;


    world.scheduler()
        .add<Emitter>()
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add(
            DamageReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.damageAmounts.size(),
        3
    );

    EXPECT_EQ(
        state.damageAmounts[0],
        10
    );

    EXPECT_EQ(
        state.damageAmounts[1],
        20
    );

    EXPECT_EQ(
        state.damageAmounts[2],
        30
    );
}


TEST(
    EventTest,
    MultipleReadersSeeSameEvents
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add<DamageEmitterSystem>(
            DamageEmitterSystem{&state}
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add(
            FirstDamageReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler()
        .add(
            SecondDamageReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.damageAmounts.size(),
        2
    );

    EXPECT_EQ(
        state.damageAmounts[0],
        1
    );

    EXPECT_EQ(
        state.damageAmounts[1],
        25
    );
}


TEST(
    EventTest,
    DifferentEventTypesAreIndependent
)
{
    ECS::World world;


    struct Emitter
    {
        void operator()(
            ECS::SystemContext& context
        )
        {
            context.events().emit(
                DamageEvent{
                    .entity = 1,
                    .amount = 25
                }
            );

            context.events().emit(
                SpawnEvent{
                    .entity = 2
                }
            );
        }
    };


    struct Reader
    {
        int damageCount = 0;

        int spawnCount = 0;


        void operator()(
            ECS::SystemContext& context
        )
        {
            damageCount =
                static_cast<int>(
                    context.events().size<DamageEvent>()
                );

            spawnCount =
                static_cast<int>(
                    context.events().size<SpawnEvent>()
                );
        }
    };


    world.scheduler()
        .add<Emitter>()
        .at(
            ECS::SystemPhase::Input
        );


    auto reader =
        world.scheduler()
            .add<Reader>()
            .at(
                ECS::SystemPhase::Simulation
            );


    world.update(
        0.016F
    );


    auto* system =
        world.scheduler().get<Reader>();


    ASSERT_NE(
        system,
        nullptr
    );

    EXPECT_EQ(
        system->damageCount,
        1
    );

    EXPECT_EQ(
        system->spawnCount,
        1
    );

    static_cast<void>(reader);
}


TEST(
    EventTest,
    ReadingDoesNotConsumeEvents
)
{
    ECS::World world;


    struct Emitter
    {
        void operator()(
            ECS::SystemContext& context
        )
        {
            context.events().emit(
                DamageEvent{
                    .entity = 1,
                    .amount = 50
                }
            );
        }
    };


    struct Reader
    {
        int firstRead = 0;

        int secondRead = 0;


        void operator()(
            ECS::SystemContext& context
        )
        {
            firstRead =
                static_cast<int>(
                    context.events().read<DamageEvent>().size()
                );

            secondRead =
                static_cast<int>(
                    context.events().read<DamageEvent>().size()
                );
        }
    };


    world.scheduler()
        .add<Emitter>()
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add<Reader>()
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    auto* reader =
        world.scheduler().get<Reader>();


    ASSERT_NE(
        reader,
        nullptr
    );

    EXPECT_EQ(
        reader->firstRead,
        1
    );

    EXPECT_EQ(
        reader->secondRead,
        1
    );
}


TEST(
    EventTest,
    EventsPropagateForwardThroughPhases
)
{
    ECS::World world;

    ExecutionState state;


    world.scheduler()
        .add<InputEmitterSystem>(
            InputEmitterSystem{&state}
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.scheduler()
        .add<SimulationReaderSystem>(
            SimulationReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler()
        .add<GameplayReaderSystem>(
            GameplayReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.scheduler()
        .add<PresentationReaderSystem>(
            PresentationReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Presentation
        );


    world.update(
        0.016F
    );


    ASSERT_EQ(
        state.phases.size(),
        4
    );

    EXPECT_EQ(
        state.phases[0],
        "Input"
    );

    EXPECT_EQ(
        state.phases[1],
        "Simulation"
    );

    EXPECT_EQ(
        state.phases[2],
        "Gameplay"
    );

    EXPECT_EQ(
        state.phases[3],
        "Presentation"
    );
}


TEST(
    EventTest,
    EventsEmittedInLaterPhaseAreNotVisibleEarlier
)
{
    ECS::World world;

    ExecutionState state;


    struct SimulationReader
    {
        explicit SimulationReader(
            ExecutionState* state
        )
            :
            state_(state)
        {
        }


        void operator()(
            ECS::SystemContext& context
        ) const
        {
            if (
                context.events()
                    .read<SpawnEvent>()
                    .empty()
            )
            {
                state_->spawnEvents = 0;
            }
            else
            {
                state_->spawnEvents = 1;
            }
        }


        ExecutionState* state_;
    };


    world.scheduler()
        .add<SimulationReader>(
            SimulationReader{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.scheduler()
        .add<GameplayEmitterSystem>()
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.spawnEvents,
        0
    );
}


TEST(
    EventTest,
    EventsAreClearedAfterUpdate
)
{
    ECS::World world;


    struct Emitter
    {
        int* executions;


        void operator()(
            ECS::SystemContext& context
        ) const
        {
            if (*executions != 0)
            {
                return;
            }


            context.events().emit(
                DamageEvent{
                    .entity = 1,
                    .amount = 10
                }
            );


            ++(*executions);
        }
    };


    int executions = 0;


    world.scheduler()
        .add(
            Emitter{
                .executions = &executions
            }
        )
        .at(
            ECS::SystemPhase::Input
        );


    world.update(
        0.016F
    );


    struct Reader
    {
        int count = 0;


        void operator()(
            ECS::SystemContext& context
        )
        {
            count =
                static_cast<int>(
                    context.events().size<DamageEvent>()
                );
        }
    };


    world.scheduler()
        .add<Reader>()
        .at(
            ECS::SystemPhase::Input
        );


    world.update(
        0.016F
    );


    auto* reader =
        world.scheduler().get<Reader>();


    ASSERT_NE(
        reader,
        nullptr
    );


    EXPECT_EQ(
        reader->count,
        0
    );
}


TEST(
    EventTest,
    CleanupEventsAreClearedBeforeNextFrame
)
{
    ECS::World world;


    world.scheduler()
        .add<CleanupEmitterSystem>()
        .at(
            ECS::SystemPhase::Cleanup
        );


    ExecutionState state;


    world.scheduler()
        .add<SimulationSpawnReaderSystem>(
            SimulationSpawnReaderSystem{&state}
        )
        .at(
            ECS::SystemPhase::Simulation
        );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.spawnEvents,
        0
    );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        state.spawnEvents,
        0
    );
}


TEST(
    EventTest,
    EmptyEventTypeReturnsEmptyRange
)
{
    ECS::World world;


    struct Reader
    {
        bool empty = false;


        void operator()(
            ECS::SystemContext& context
        )
        {
            empty =
                context.events()
                    .read<DamageEvent>()
                    .empty();
        }
    };


    world.scheduler()
        .add<Reader>()
        .at(
            ECS::SystemPhase::Input
        );


    world.update(
        0.016F
    );


    auto* reader =
        world.scheduler().get<Reader>();


    ASSERT_NE(
        reader,
        nullptr
    );

    EXPECT_TRUE(
        reader->empty
    );
}
