#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityManager.hpp"

#include <gtest/gtest.h>


namespace
{


TEST(
    EntityManagerTest,
    CreatesValidEntities
)
{
    ECS::EntityManager manager;

    const auto first =
        manager.create();

    const auto second =
        manager.create();

    EXPECT_TRUE(
        manager.isValid(first)
    );

    EXPECT_TRUE(
        manager.isValid(second)
    );

    EXPECT_NE(
        first,
        second
    );
}


TEST(
    EntityManagerTest,
    DestroyedEntityBecomesInvalid
)
{
    ECS::EntityManager manager;

    const auto entity =
        manager.create();

    ASSERT_TRUE(
        manager.isValid(entity)
    );

    manager.destroy(
        entity
    );

    EXPECT_FALSE(
        manager.isValid(entity)
    );
}


TEST(
    EntityManagerTest,
    DestroyedEntityCanBeReusedWithNewGeneration
)
{
    ECS::EntityManager manager;

    const auto first =
        manager.create();

    manager.destroy(
        first
    );

    const auto second =
        manager.create();

    EXPECT_TRUE(
        manager.isValid(second)
    );

    EXPECT_NE(
        first,
        second
    );
}


TEST(
    EntityManagerTest,
    DestroyedEntityCannotBeDestroyedTwice
)
{
    ECS::EntityManager manager;

    const auto entity =
        manager.create();

    manager.destroy(
        entity
    );

    EXPECT_NO_FATAL_FAILURE(
        manager.destroy(entity)
    );

    EXPECT_FALSE(
        manager.isValid(entity)
    );
}


}
