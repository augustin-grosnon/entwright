#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/Scene/SceneManager.hpp"

#include <gtest/gtest.h>


namespace
{


TEST(
    SceneManagerTest,
    CreateProducesValidScene
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    EXPECT_TRUE(
        scenes.isValid(scene)
    );

    EXPECT_EQ(
        scenes.size(),
        1
    );

    EXPECT_TRUE(
        scenes.get(scene).isActive()
    );
}


TEST(
    SceneManagerTest,
    SceneCanBePausedAndActivated
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    scenes.pause(scene);

    EXPECT_TRUE(
        scenes.get(scene).isPaused()
    );

    EXPECT_FALSE(
        scenes.isActive(scene)
    );

    scenes.activate(scene);

    EXPECT_TRUE(
        scenes.get(scene).isActive()
    );

    EXPECT_FALSE(
        scenes.get(scene).isPaused()
    );
}


TEST(
    SceneManagerTest,
    EntityCanBeAssignedToScene
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    scenes.assign(
        entity,
        scene
    );

    ASSERT_TRUE(
        scenes.scene(entity).has_value()
    );

    EXPECT_EQ(
        scenes.scene(entity),
        scene
    );

    EXPECT_EQ(
        scenes.entities(scene).size(),
        1
    );

    EXPECT_EQ(
        scenes.entities(scene).front(),
        entity
    );
}


TEST(
    SceneManagerTest,
    EntityCanMoveBetweenScenes
)
{
    ECS::SceneManager scenes;

    const auto first =
        scenes.create();

    const auto second =
        scenes.create();

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    scenes.assign(
        entity,
        first
    );

    scenes.assign(
        entity,
        second
    );

    EXPECT_EQ(
        scenes.scene(entity),
        second
    );

    EXPECT_TRUE(
        scenes.entities(first).empty()
    );

    ASSERT_EQ(
        scenes.entities(second).size(),
        1
    );

    EXPECT_EQ(
        scenes.entities(second).front(),
        entity
    );
}


TEST(
    SceneManagerTest,
    EntityCanBeRemovedFromScene
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    scenes.assign(
        entity,
        scene
    );

    scenes.remove(
        entity
    );

    EXPECT_FALSE(
        scenes.scene(entity).has_value()
    );

    EXPECT_TRUE(
        scenes.entities(scene).empty()
    );
}


TEST(
    SceneManagerTest,
    AssigningToInvalidSceneDoesNothing
)
{
    ECS::SceneManager scenes;

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    const ECS::SceneHandle invalid;

    scenes.assign(
        entity,
        invalid
    );

    EXPECT_FALSE(
        scenes.scene(entity).has_value()
    );
}


TEST(
    SceneManagerTest,
    EntityCannotAppearTwiceInSameScene
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    scenes.assign(
        entity,
        scene
    );

    scenes.assign(
        entity,
        scene
    );

    EXPECT_EQ(
        scenes.entities(scene).size(),
        1
    );
}


TEST(
    SceneManagerTest,
    InvalidSceneHandleIsRejected
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    const ECS::SceneHandle invalid{
        scene.index(),
        scene.generation() + 1
    };

    EXPECT_FALSE(
        scenes.isValid(invalid)
    );
}


TEST(
    SceneManagerTest,
    RemovingUnknownEntityIsSafe
)
{
    ECS::SceneManager scenes;

    const ECS::Entity entity{
        .id = 42,
        .generation = 7
    };

    EXPECT_NO_THROW(
        scenes.remove(entity)
    );

    EXPECT_FALSE(
        scenes.scene(entity).has_value()
    );
}


TEST(
    SceneManagerTest,
    InvalidSceneHandleCannotBeActivatedOrPaused
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    const ECS::SceneHandle invalid{
        scene.index(),
        scene.generation() + 1
    };

    scenes.pause(invalid);
    scenes.activate(invalid);

    EXPECT_TRUE(
        scenes.get(scene).isActive()
    );
}


TEST(
    SceneManagerTest,
    MovingEntityRemovesItFromPreviousScene
)
{
    ECS::SceneManager scenes;

    const auto first =
        scenes.create();

    const auto second =
        scenes.create();

    const ECS::Entity firstEntity{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity secondEntity{
        .id = 2,
        .generation = 0
    };

    scenes.assign(
        firstEntity,
        first
    );

    scenes.assign(
        secondEntity,
        first
    );

    scenes.assign(
        firstEntity,
        second
    );

    EXPECT_EQ(
        scenes.entities(first).size(),
        1
    );

    EXPECT_EQ(
        scenes.entities(first).front(),
        secondEntity
    );

    EXPECT_EQ(
        scenes.entities(second).size(),
        1
    );

    EXPECT_EQ(
        scenes.entities(second).front(),
        firstEntity
    );
}


TEST(
    SceneManagerTest,
    AssigningInvalidScenePreservesExistingAssignment
)
{
    ECS::SceneManager scenes;

    const auto scene =
        scenes.create();

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    scenes.assign(
        entity,
        scene
    );

    scenes.assign(
        entity,
        ECS::SceneHandle{}
    );

    EXPECT_EQ(
        scenes.scene(entity),
        scene
    );

    EXPECT_EQ(
        scenes.entities(scene).size(),
        1
    );

    EXPECT_EQ(
        scenes.entities(scene).front(),
        entity
    );
}


}
