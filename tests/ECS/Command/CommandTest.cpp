#include "ECS/World/World.hpp"
#include "ECS/Command/CommandBuffer.hpp"

#include <gtest/gtest.h>


namespace
{


struct Position
{
    float x;
    float y;
};


struct Velocity
{
    float x;
    float y;
};


}


TEST(
    ECSCommandTest,
    AddIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );


    EXPECT_FALSE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_EQ(
        world.commands().size(),
        1
    );

    EXPECT_FALSE(
        world.commands().empty()
    );


    world.commit();


    EXPECT_TRUE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).x,
        10.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).y,
        20.0F
    );

    EXPECT_TRUE(
        world.commands().empty()
    );
}


TEST(
    ECSCommandTest,
    RemoveIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );


    world.commands().remove<Position>(
        entity
    );


    EXPECT_TRUE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_EQ(
        world.commands().size(),
        1
    );


    world.commit();


    EXPECT_FALSE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_TRUE(
        world.commands().empty()
    );
}


TEST(
    ECSCommandTest,
    DestroyIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );


    world.commands().destroy(
        entity
    );


    EXPECT_TRUE(
        world.isValid(
            entity
        )
    );

    EXPECT_TRUE(
        world.has<Position>(
            entity
        )
    );


    world.commit();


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

    EXPECT_TRUE(
        world.commands().empty()
    );
}


TEST(
    ECSCommandTest,
    ReplaceIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );


    world.commands().replace(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );


    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).x,
        1.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).y,
        2.0F
    );


    world.commit();


    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).x,
        10.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).y,
        20.0F
    );

    EXPECT_TRUE(
        world.commands().empty()
    );
}


TEST(
    ECSCommandTest,
    AddReplaceExecutesInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().replace(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );


    world.commit();


    ASSERT_TRUE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).x,
        10.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).y,
        20.0F
    );
}


TEST(
    ECSCommandTest,
    ReplaceRemoveExecutesInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );


    world.commands().replace(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    world.commands().remove<Position>(
        entity
    );


    world.commit();


    EXPECT_FALSE(
        world.has<Position>(
            entity
        )
    );
}


TEST(
    ECSCommandTest,
    MultipleCommandsExecuteInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );


    EXPECT_EQ(
        world.commands().size(),
        2
    );


    world.commit();


    EXPECT_TRUE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_TRUE(
        world.has<Velocity>(
            entity
        )
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).x,
        1.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Velocity>(
            entity
        ).x,
        3.0F
    );

    EXPECT_TRUE(
        world.commands().empty()
    );
}


TEST(
    ECSCommandTest,
    AddAndRemoveExecuteInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().remove<Position>(
        entity
    );


    world.commit();


    EXPECT_FALSE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_TRUE(
        world.commands().empty()
    );
}


TEST(
    ECSCommandTest,
    RemoveAndAddExecuteInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );


    world.commands().remove<Position>(
        entity
    );

    world.commands().add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );


    world.commit();


    EXPECT_TRUE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).x,
        10.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            entity
        ).y,
        20.0F
    );
}


TEST(
    ECSCommandTest,
    DestroyBeforeAddDoesNotAddComponent
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().destroy(entity);

    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commit();


    EXPECT_FALSE(world.isValid(entity));
    EXPECT_FALSE(world.has<Position>(entity));
}


TEST(
    ECSCommandTest,
    AddBeforeDestroyRemovesComponent
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().destroy(entity);

    world.commit();


    EXPECT_FALSE(world.isValid(entity));
    EXPECT_FALSE(world.has<Position>(entity));
}


TEST(
    ECSCommandTest,
    DestroyRemovesAllComponents
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );


    world.commands().destroy(
        entity
    );

    world.commit();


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

    EXPECT_FALSE(
        world.has<Velocity>(
            entity
        )
    );
}


TEST(
    ECSCommandTest,
    EmptyCommitIsSafe
)
{
    ECS::World world;


    EXPECT_TRUE(
        world.commands().empty()
    );

    EXPECT_EQ(
        world.commands().size(),
        0
    );


    world.commit();


    EXPECT_TRUE(
        world.commands().empty()
    );

    EXPECT_EQ(
        world.commands().size(),
        0
    );
}


TEST(
    ECSCommandTest,
    ClearRemovesPendingCommands
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );


    EXPECT_EQ(
        world.commands().size(),
        2
    );


    world.commands().clear();


    EXPECT_TRUE(
        world.commands().empty()
    );

    EXPECT_EQ(
        world.commands().size(),
        0
    );


    world.commit();


    EXPECT_FALSE(
        world.has<Position>(
            entity
        )
    );

    EXPECT_FALSE(
        world.has<Velocity>(
            entity
        )
    );
}


TEST(
    ECSCommandTest,
    CommandsForMultipleEntitiesAreExecuted
)
{
    ECS::World world;

    const auto first =
        world.create();

    const auto second =
        world.create();


    world.commands().add(
        first,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().add(
        second,
        Position{
            .x = 3.0F,
            .y = 4.0F
        }
    );


    world.commit();


    EXPECT_TRUE(
        world.has<Position>(
            first
        )
    );

    EXPECT_TRUE(
        world.has<Position>(
            second
        )
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            first
        ).x,
        1.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(
            second
        ).x,
        3.0F
    );
}


TEST(
    ECSCommandTest,
    InvalidEntityCommandsAreSafe
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.destroy(
        entity
    );


    world.commands().add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    world.commands().remove<Position>(
        entity
    );

    world.commands().destroy(
        entity
    );


    EXPECT_NO_THROW(
        world.commit()
    );


    EXPECT_FALSE(
        world.isValid(
            entity
        )
    );
}
