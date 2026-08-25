#include "ECS/Scene/Layer.hpp"
#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


namespace
{


TEST(
    ECSCommandWorldTest,
    SetSceneIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto scene =
        world.scenes().create();

    const auto entity =
        world.create();

    world.commands().setScene(
        entity,
        scene
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );

    world.commit();

    EXPECT_EQ(
        world.scene(entity),
        scene
    );
}


TEST(
    ECSCommandWorldTest,
    SetLayerIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto layer =
        world.layers().create(
            "Gameplay"
        );

    const auto entity =
        world.create();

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
    ECSCommandWorldTest,
    SetParentIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto parent =
        world.create();

    const auto child =
        world.create();

    world.commands().setParent(
        child,
        parent
    );

    EXPECT_FALSE(
        world.parent(child).has_value()
    );

    world.commit();

    EXPECT_EQ(
        world.parent(child),
        parent
    );
}


TEST(
    ECSCommandWorldTest,
    SceneCommandsExecuteInOrder
)
{
    ECS::World world;

    const auto first =
        world.scenes().create();

    const auto second =
        world.scenes().create();

    const auto entity =
        world.create();

    world.commands().setScene(
        entity,
        first
    );

    world.commands().setScene(
        entity,
        second
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );

    world.commit();

    EXPECT_EQ(
        world.scene(entity),
        second
    );

    EXPECT_TRUE(
        world.scenes().entities(first).empty()
    );

    ASSERT_EQ(
        world.scenes().entities(second).size(),
        1
    );

    EXPECT_EQ(
        world.scenes().entities(second).front(),
        entity
    );
}


TEST(
    ECSCommandWorldTest,
    ParentCommandsExecuteInOrder
)
{
    ECS::World world;

    const auto firstParent =
        world.create();

    const auto secondParent =
        world.create();

    const auto child =
        world.create();

    world.commands().setParent(
        child,
        firstParent
    );

    world.commands().setParent(
        child,
        secondParent
    );

    EXPECT_FALSE(
        world.parent(child).has_value()
    );

    world.commit();

    EXPECT_EQ(
        world.parent(child),
        secondParent
    );

    EXPECT_TRUE(
        world.children(firstParent).empty()
    );

    ASSERT_EQ(
        world.children(secondParent).size(),
        1
    );

    EXPECT_EQ(
        world.children(secondParent).front(),
        child
    );
}


}
