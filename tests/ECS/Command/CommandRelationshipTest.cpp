#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


TEST(
    ECSCommandRelationshipTest,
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

    EXPECT_TRUE(
        world.children(parent).empty()
    );


    world.commit();


    ASSERT_TRUE(
        world.parent(child).has_value()
    );

    EXPECT_EQ(
        *world.parent(child),
        parent
    );

    ASSERT_EQ(
        world.children(parent).size(),
        1
    );

    EXPECT_EQ(
        world.children(parent).front(),
        child
    );
}


TEST(
    ECSCommandRelationshipTest,
    DetachIsDeferredUntilCommit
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

    world.commands().detach(
        child
    );


    ASSERT_TRUE(
        world.parent(child).has_value()
    );


    world.commit();


    EXPECT_FALSE(
        world.parent(child).has_value()
    );

    EXPECT_TRUE(
        world.children(parent).empty()
    );
}


TEST(
    ECSCommandRelationshipTest,
    SetParentThenDetachExecutesInOrder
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

    world.commands().detach(
        child
    );


    world.commit();


    EXPECT_FALSE(
        world.parent(child).has_value()
    );

    EXPECT_TRUE(
        world.children(parent).empty()
    );
}


TEST(
    ECSCommandRelationshipTest,
    DetachThenSetParentExecutesInOrder
)
{
    ECS::World world;

    const auto firstParent =
        world.create();

    const auto secondParent =
        world.create();

    const auto child =
        world.create();


    world.setParent(
        child,
        firstParent
    );


    world.commands().detach(
        child
    );

    world.commands().setParent(
        child,
        secondParent
    );


    world.commit();


    ASSERT_TRUE(
        world.parent(child).has_value()
    );

    EXPECT_EQ(
        *world.parent(child),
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


TEST(
    ECSCommandRelationshipTest,
    SetParentForInvalidChildIsSafe
)
{
    ECS::World world;

    const auto parent =
        world.create();

    const auto child =
        world.create();


    world.destroy(
        child
    );


    world.commands().setParent(
        child,
        parent
    );


    EXPECT_NO_THROW(
        world.commit()
    );

    EXPECT_TRUE(
        world.children(parent).empty()
    );
}


TEST(
    ECSCommandRelationshipTest,
    SetParentForInvalidParentIsSafe
)
{
    ECS::World world;

    const auto parent =
        world.create();

    const auto child =
        world.create();


    world.destroy(
        parent
    );


    world.commands().setParent(
        child,
        parent
    );


    EXPECT_NO_THROW(
        world.commit()
    );

    EXPECT_FALSE(
        world.parent(child).has_value()
    );
}


TEST(
    ECSCommandRelationshipTest,
    DestroyChildRemovesParentRelationship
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

    world.commands().destroy(
        child
    );


    world.commit();


    EXPECT_FALSE(
        world.isValid(child)
    );

    EXPECT_TRUE(
        world.children(parent).empty()
    );
}


TEST(
    ECSCommandRelationshipTest,
    DestroyParentDetachesChildren
)
{
    ECS::World world;

    const auto parent =
        world.create();

    const auto firstChild =
        world.create();

    const auto secondChild =
        world.create();


    world.setParent(
        firstChild,
        parent
    );

    world.setParent(
        secondChild,
        parent
    );


    world.commands().destroy(
        parent
    );


    world.commit();


    EXPECT_FALSE(
        world.isValid(parent)
    );

    EXPECT_FALSE(
        world.parent(firstChild).has_value()
    );

    EXPECT_FALSE(
        world.parent(secondChild).has_value()
    );
}


TEST(
    ECSCommandRelationshipTest,
    SelfParentIsRejected
)
{
    ECS::World world;

    const auto entity =
        world.create();


    world.commands().setParent(
        entity,
        entity
    );


    EXPECT_NO_THROW(
        world.commit()
    );


    EXPECT_FALSE(
        world.parent(entity).has_value()
    );

    EXPECT_TRUE(
        world.children(entity).empty()
    );
}
