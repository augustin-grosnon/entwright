#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


TEST(
    ECSCommandLayerTest,
    SetLayerIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto layer =
        world.layers().create(
            "Gameplay"
        );


    world.commands().setLayer(
        entity,
        layer
    );


    EXPECT_EQ(
        world.layer(entity),
        ECS::DefaultLayer
    );


    world.commit();


    EXPECT_EQ(
        world.layer(entity),
        layer
    );
}


TEST(
    ECSCommandLayerTest,
    SetLayerExecutesInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto first =
        world.layers().create(
            "First"
        );

    const auto second =
        world.layers().create(
            "Second"
        );


    world.commands().setLayer(
        entity,
        first
    );

    world.commands().setLayer(
        entity,
        second
    );


    world.commit();


    EXPECT_EQ(
        world.layer(entity),
        second
    );
}


TEST(
    ECSCommandLayerTest,
    InvalidLayerIsIgnored
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().setLayer(
        entity,
        ECS::InvalidLayer
    );


    world.commit();


    EXPECT_EQ(
        world.layer(entity),
        ECS::DefaultLayer
    );
}


TEST(
    ECSCommandLayerTest,
    SetLayerForInvalidEntityIsSafe
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto layer =
        world.layers().create(
            "Gameplay"
        );


    world.destroy(
        entity
    );


    world.commands().setLayer(
        entity,
        layer
    );


    EXPECT_NO_THROW(
        world.commit()
    );

    EXPECT_FALSE(
        world.isValid(entity)
    );
}


TEST(
    ECSCommandLayerTest,
    DestroyRemovesLayerState
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto layer =
        world.layers().create(
            "Gameplay"
        );


    world.setLayer(
        entity,
        layer
    );

    world.commands().destroy(
        entity
    );


    world.commit();


    EXPECT_FALSE(
        world.isValid(entity)
    );
}
