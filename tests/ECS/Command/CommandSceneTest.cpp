#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


TEST(
    ECSCommandSceneTest,
    SetSceneIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto scene =
        world.scenes().create();


    world.commands().setScene(
        entity,
        scene
    );


    EXPECT_FALSE(
        world.scene(entity).has_value()
    );


    world.commit();


    ASSERT_TRUE(
        world.scene(entity).has_value()
    );

    EXPECT_EQ(
        *world.scene(entity),
        scene
    );
}


TEST(
    ECSCommandSceneTest,
    RemoveFromSceneIsDeferredUntilCommit
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto scene =
        world.scenes().create();


    world.setScene(
        entity,
        scene
    );

    world.commands().removeFromScene(
        entity
    );


    ASSERT_TRUE(
        world.scene(entity).has_value()
    );


    world.commit();


    EXPECT_FALSE(
        world.scene(entity).has_value()
    );
}


TEST(
    ECSCommandSceneTest,
    SetSceneThenRemoveFromSceneExecutesInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto scene =
        world.scenes().create();


    world.commands().setScene(
        entity,
        scene
    );

    world.commands().removeFromScene(
        entity
    );


    world.commit();


    EXPECT_FALSE(
        world.scene(entity).has_value()
    );
}


TEST(
    ECSCommandSceneTest,
    RemoveFromSceneThenSetSceneExecutesInOrder
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto first =
        world.scenes().create();

    const auto second =
        world.scenes().create();


    world.setScene(
        entity,
        first
    );


    world.commands().removeFromScene(
        entity
    );

    world.commands().setScene(
        entity,
        second
    );


    world.commit();


    ASSERT_TRUE(
        world.scene(entity).has_value()
    );

    EXPECT_EQ(
        *world.scene(entity),
        second
    );
}


TEST(
    ECSCommandSceneTest,
    SetSceneToInvalidSceneIsSafe
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().setScene(
        entity,
        ECS::SceneHandle{}
    );


    EXPECT_NO_THROW(
        world.commit()
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );
}


TEST(
    ECSCommandSceneTest,
    SetSceneForInvalidEntityIsSafe
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto scene =
        world.scenes().create();


    world.destroy(
        entity
    );


    world.commands().setScene(
        entity,
        scene
    );


    EXPECT_NO_THROW(
        world.commit()
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );
}


TEST(
    ECSCommandSceneTest,
    DestroyRemovesSceneMembership
)
{
    ECS::World world;

    const auto entity =
        world.create();

    const auto scene =
        world.scenes().create();


    world.setScene(
        entity,
        scene
    );

    world.commands().destroy(
        entity
    );


    world.commit();


    EXPECT_FALSE(
        world.isValid(entity)
    );

    EXPECT_FALSE(
        world.scene(entity).has_value()
    );

    EXPECT_TRUE(
        world.scenes().entities(scene).empty()
    );
}
