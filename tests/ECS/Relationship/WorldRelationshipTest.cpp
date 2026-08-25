#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


namespace
{


TEST(
    WorldRelationshipTest,
    InvalidChildCannotBeParented
)
{
    ECS::World world;

    const auto child =
        world.create();

    const auto parent =
        world.create();

    world.destroy(
        child
    );

    world.setParent(
        child,
        parent
    );

    EXPECT_FALSE(
        world.parent(child).has_value()
    );

    EXPECT_FALSE(
        world.hasChildren(parent)
    );
}


TEST(
    WorldRelationshipTest,
    InvalidParentCannotBeAssigned
)
{
    ECS::World world;

    const auto child =
        world.create();

    const auto parent =
        world.create();

    world.destroy(
        parent
    );

    world.setParent(
        child,
        parent
    );

    EXPECT_FALSE(
        world.parent(child).has_value()
    );

    EXPECT_FALSE(
        world.hasChildren(parent)
    );
}


TEST(
    WorldRelationshipTest,
    DestroyingParentDetachesChildren
)
{
    ECS::World world;

    const auto parent =
        world.create();

    const auto child =
        world.create();

    world.setParent(
        child,
        parent
    );

    world.destroy(
        parent
    );

    EXPECT_FALSE(
        world.isValid(parent)
    );

    EXPECT_TRUE(
        world.isValid(child)
    );

    EXPECT_FALSE(
        world.parent(child).has_value()
    );
}


TEST(
    WorldRelationshipTest,
    DestroyingChildRemovesRelationship
)
{
    ECS::World world;

    const auto parent =
        world.create();

    const auto child =
        world.create();

    world.setParent(
        child,
        parent
    );

    world.destroy(
        child
    );

    EXPECT_FALSE(
        world.isValid(child)
    );

    EXPECT_FALSE(
        world.hasChildren(parent)
    );
}


}
