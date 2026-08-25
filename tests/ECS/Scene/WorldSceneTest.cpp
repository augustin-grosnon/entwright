#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


namespace
{


TEST(
    WorldSceneTest,
    EntityCanBeAssignedToScene
)
{
    ECS::World world;

    const auto scene =
        world.scenes().create();

    const auto entity =
        world.create();

    world.setScene(
        entity,
        scene
    );

    ASSERT_TRUE(
        world.scene(entity).has_value()
    );

    EXPECT_EQ(
        world.scene(entity).value(),
        scene
    );

    ASSERT_EQ(
        world.scenes().entities(scene).size(),
        1
    );

    EXPECT_EQ(
        world.scenes().entities(scene).front(),
        entity
    );
}


TEST(
    WorldSceneTest,
    InvalidEntityCannotBeAssignedToScene
)
{
    ECS::World world;

    const auto scene =
        world.scenes().create();

    const auto entity =
        world.create();

    world.destroy(
        entity
    );

    world.setScene(
        entity,
        scene
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );

    EXPECT_TRUE(
        world.scenes().entities(scene).empty()
    );
}


TEST(
    WorldSceneTest,
    InvalidSceneDoesNotChangeAssignment
)
{
    ECS::World world;

    const auto scene =
        world.scenes().create();

    const auto entity =
        world.create();

    world.setScene(
        entity,
        scene
    );

    world.setScene(
        entity,
        ECS::SceneHandle{}
    );

    EXPECT_EQ(
        world.scene(entity),
        scene
    );
}


TEST(
    WorldSceneTest,
    DestroyingEntityRemovesSceneMembership
)
{
    ECS::World world;

    const auto scene =
        world.scenes().create();

    const auto entity =
        world.create();

    world.setScene(
        entity,
        scene
    );

    world.destroy(
        entity
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );

    EXPECT_TRUE(
        world.scenes().entities(scene).empty()
    );
}


}
