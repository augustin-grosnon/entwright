#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <vector>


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


struct Health
{
    int value;
};


struct Mana
{
    int value;
};


auto createPosition(
    ECS::World& world,
    float x = 0.0F,
    float y = 0.0F
) -> ECS::Entity
{
    const auto entity =
        world.create();

    world.add(
        entity,
        Position{
            .x = x,
            .y = y
        }
    );

    return entity;
}


auto createPositionVelocity(
    ECS::World& world
) -> ECS::Entity
{
    const auto entity =
        createPosition(world);

    world.add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );

    return entity;
}


TEST(
    QueryTest,
    SingleComponentQueryFindsMatchingEntities
)
{
    ECS::World world;

    const auto first =
        createPosition(world, 1.0F, 2.0F);

    const auto second =
        createPosition(world, 3.0F, 4.0F);

    const auto unrelated =
        world.create();

    world.add(
        unrelated,
        Velocity{
            .x = 5.0F,
            .y = 6.0F
        }
    );

    std::vector<ECS::Entity> found;

    for (
        const auto [position] :
        world.query<Position>().build()
    )
    {
        static_cast<void>(position);

        const auto entity =
            (position.x == 1.0F)
                ? first
                : second;

        found.push_back(entity);
    }

    ASSERT_EQ(
        found.size(),
        2
    );

    EXPECT_NE(
        std::ranges::find(found, first),
        found.end()
    );

    EXPECT_NE(
        std::ranges::find(found, second),
        found.end()
    );

    EXPECT_EQ(
        std::ranges::find(found, unrelated),
        found.end()
    );
}


TEST(
    QueryTest,
    QueryProvidesMutableComponentReferences
)
{
    ECS::World world;

    const auto entity =
        createPosition(
            world,
            1.0F,
            2.0F
        );

    for (
        auto [position] :
        world.query<Position>().build()
    )
    {
        position.x = 10.0F;
        position.y = 20.0F;
    }

    EXPECT_FLOAT_EQ(
        world.get<Position>(entity).x,
        10.0F
    );

    EXPECT_FLOAT_EQ(
        world.get<Position>(entity).y,
        20.0F
    );
}


TEST(
    QueryTest,
    MultiComponentQueryRequiresEveryRequiredComponent
)
{
    ECS::World world;

    const auto matching =
        createPositionVelocity(world);

    createPosition(world);

    const auto velocityOnly =
        world.create();

    world.add(
        velocityOnly,
        Velocity{}
    );

    std::size_t count = 0;

    for (
        const auto [position, velocity] :
        world.query<
            Position,
            Velocity
        >().build()
    )
    {
        static_cast<void>(position);
        static_cast<void>(velocity);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.has<Position>(matching)
    );

    EXPECT_TRUE(
        world.has<Velocity>(matching)
    );
}


TEST(
    QueryTest,
    ExcludedComponentIsNotMatched
)
{
    ECS::World world;

    const auto matching =
        createPosition(world);

    const auto excluded =
        createPositionVelocity(world);

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<Velocity>()
            .build()
    )
    {
        EXPECT_EQ(
            position.x,
            0.0F
        );

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.has<Position>(matching)
    );

    EXPECT_TRUE(
        world.has<Position>(excluded)
    );
}


TEST(
    QueryTest,
    MultipleExcludedComponentsAreApplied
)
{
    ECS::World world;

    const auto positionOnly =
        createPosition(world);

    const auto positionVelocity =
        createPositionVelocity(world);

    const auto positionHealth =
        createPosition(world);

    world.add(
        positionHealth,
        Health{100}
    );

    const auto positionVelocityHealth =
        createPositionVelocity(world);

    world.add(
        positionVelocityHealth,
        Health{50}
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<
                Velocity,
                Health
            >()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.has<Position>(positionOnly)
    );

    EXPECT_TRUE(
        world.has<Position>(positionVelocity)
    );

    EXPECT_TRUE(
        world.has<Position>(positionHealth)
    );

    EXPECT_TRUE(
        world.has<Position>(positionVelocityHealth)
    );
}


TEST(
    QueryTest,
    QueryReturnsEmptyForMissingRequiredStorage
)
{
    ECS::World world;

    const auto entity =
        world.create();

    world.add(
        entity,
        Position{}
    );

    std::size_t count = 0;

    for (
        const auto [health] :
        world.query<Health>().build()
    )
    {
        static_cast<void>(health);

        ++count;
    }

    EXPECT_EQ(
        count,
        0
    );
}


TEST(
    QueryTest,
    QueryReturnsEmptyWhenRequiredComponentsNeverOverlap
)
{
    ECS::World world;

    createPosition(world);

    const auto velocityEntity =
        world.create();

    world.add(
        velocityEntity,
        Velocity{}
    );

    std::size_t count = 0;

    for (
        const auto [position, velocity] :
        world.query<
            Position,
            Velocity
        >().build()
    )
    {
        static_cast<void>(position);
        static_cast<void>(velocity);

        ++count;
    }

    EXPECT_EQ(
        count,
        0
    );
}


TEST(
    QueryTest,
    QueryCanMatchMultipleEntities
)
{
    ECS::World world;

    createPositionVelocity(world);
    createPositionVelocity(world);
    createPositionVelocity(world);

    std::size_t count = 0;

    for (
        const auto [position, velocity] :
        world.query<
            Position,
            Velocity
        >().build()
    )
    {
        static_cast<void>(position);
        static_cast<void>(velocity);

        ++count;
    }

    EXPECT_EQ(
        count,
        3
    );
}


TEST(
    QueryTest,
    DestroyedEntityIsNotReturned
)
{
    ECS::World world;

    const auto alive =
        createPosition(
            world,
            1.0F
        );

    const auto destroyed =
        createPosition(
            world,
            2.0F
        );

    world.destroy(destroyed);

    std::vector<float> values;

    for (
        const auto [position] :
        world.query<Position>().build()
    )
    {
        values.push_back(
            position.x
        );
    }

    ASSERT_EQ(
        values.size(),
        1
    );

    EXPECT_FLOAT_EQ(
        values.front(),
        1.0F
    );

    EXPECT_TRUE(
        world.isValid(alive)
    );

    EXPECT_FALSE(
        world.isValid(destroyed)
    );
}


TEST(
    QueryTest,
    RemovingComponentExcludesEntity
)
{
    ECS::World world;

    const auto first =
        createPosition(
            world,
            1.0F
        );

    const auto second =
        createPosition(
            world,
            2.0F
        );

    world.remove<Position>(
        second
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>().build()
    )
    {
        EXPECT_FLOAT_EQ(
            position.x,
            1.0F
        );

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.has<Position>(first)
    );

    EXPECT_FALSE(
        world.has<Position>(second)
    );
}


TEST(
    QueryTest,
    AddingComponentMakesEntityMatch
)
{
    ECS::World world;

    const auto entity =
        createPosition(world);

    std::size_t before = 0;

    for (
        const auto [position, velocity] :
        world.query<
            Position,
            Velocity
        >().build()
    )
    {
        static_cast<void>(position);
        static_cast<void>(velocity);

        ++before;
    }

    EXPECT_EQ(
        before,
        0
    );

    world.add(
        entity,
        Velocity{}
    );

    std::size_t after = 0;

    for (
        const auto [position, velocity] :
        world.query<
            Position,
            Velocity
        >().build()
    )
    {
        EXPECT_FLOAT_EQ(
            position.x,
            0.0F
        );

        EXPECT_FLOAT_EQ(
            velocity.x,
            0.0F
        );

        ++after;
    }

    EXPECT_EQ(
        after,
        1
    );
}


TEST(
    QueryTest,
    ExistingQueryReflectsComponentChanges
)
{
    ECS::World world;

    const auto entity =
        createPosition(world);

    auto query =
        world.query<Position>()
            .exclude<Velocity>()
            .build();

    std::size_t before = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++before;
    }

    EXPECT_EQ(
        before,
        1
    );

    world.add(
        entity,
        Velocity{}
    );

    std::size_t afterAdd = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++afterAdd;
    }

    EXPECT_EQ(
        afterAdd,
        0
    );

    world.remove<Velocity>(
        entity
    );

    std::size_t afterRemove = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++afterRemove;
    }

    EXPECT_EQ(
        afterRemove,
        1
    );
}


TEST(
    QueryTest,
    MultipleQueriesWithDifferentDefinitionsRemainIndependent
)
{
    ECS::World world;

    createPosition(world);

    createPositionVelocity(world);

    std::size_t withoutVelocity = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<Velocity>()
            .build()
    )
    {
        static_cast<void>(position);

        ++withoutVelocity;
    }

    std::size_t withoutHealth = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<Health>()
            .build()
    )
    {
        static_cast<void>(position);

        ++withoutHealth;
    }

    EXPECT_EQ(
        withoutVelocity,
        1
    );

    EXPECT_EQ(
        withoutHealth,
        2
    );
}


TEST(
    QueryTest,
    OptionalComponentIsReturnedWhenPresent
)
{
    ECS::World world;

    const auto entity =
        createPosition(world);

    world.add(
        entity,
        Health{
            .value = 100
        }
    );

    std::size_t count = 0;

    for (
        const auto [position, health] :
        world.query<Position>()
            .optional<Health>()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;

        ASSERT_NE(
            health,
            nullptr
        );

        EXPECT_EQ(
            health->value,
            100
        );
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    OptionalComponentIsNullWhenAbsent
)
{
    ECS::World world;

    createPosition(world);

    std::size_t count = 0;

    for (
        const auto [position, health] :
        world.query<Position>()
            .optional<Health>()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;

        EXPECT_EQ(
            health,
            nullptr
        );
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    OptionalComponentDoesNotAffectMatching
)
{
    ECS::World world;

    const auto withoutHealth =
        createPosition(world);

    const auto withHealth =
        createPosition(world);

    world.add(
        withHealth,
        Health{
            .value = 50
        }
    );

    std::size_t count = 0;

    bool foundWithoutHealth = false;
    bool foundWithHealth = false;

    for (
        const auto [position, health] :
        world.query<Position>()
            .optional<Health>()
            .build()
    )
    {
        if (position.x == 0.0F && health == nullptr)
        {
            foundWithoutHealth = true;
        }

        if (position.x == 0.0F && health != nullptr)
        {
            foundWithHealth = true;
        }

        ++count;
    }

    EXPECT_EQ(
        count,
        2
    );

    EXPECT_TRUE(
        world.has<Position>(withoutHealth)
    );

    EXPECT_TRUE(
        world.has<Position>(withHealth)
    );

    EXPECT_TRUE(
        foundWithoutHealth
    );

    EXPECT_TRUE(
        foundWithHealth
    );
}


TEST(
    QueryTest,
    MultipleOptionalComponentsAreReturnedIndependently
)
{
    ECS::World world;

    const auto first =
        createPosition(world);

    world.add(
        first,
        Health{100}
    );

    const auto second =
        createPosition(world);

    world.add(
        second,
        Mana{50}
    );

    const auto third =
        createPosition(world);

    world.add(
        third,
        Health{75}
    );

    world.add(
        third,
        Mana{25}
    );

    std::size_t count = 0;

    for (
        const auto [position, health, mana] :
        world.query<Position>()
            .optional<Health>()
            .optional<Mana>()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;

        if (health != nullptr)
        {
            EXPECT_TRUE(
                health->value == 100 ||
                health->value == 75
            );
        }

        if (mana != nullptr)
        {
            EXPECT_TRUE(
                mana->value == 50 ||
                mana->value == 25
            );
        }
    }

    EXPECT_EQ(
        count,
        3
    );
}


TEST(
    QueryTest,
    OptionalComponentCanBeAddedAfterQueryConstruction
)
{
    ECS::World world;

    const auto entity =
        createPosition(world);

    auto query =
        world.query<Position>()
            .optional<Health>()
            .build();

    for (
        const auto [position, health] :
        query
    )
    {
        static_cast<void>(position);

        EXPECT_EQ(
            health,
            nullptr
        );
    }

    world.add(
        entity,
        Health{
            .value = 100
        }
    );

    for (
        const auto [position, health] :
        query
    )
    {
        static_cast<void>(position);

        ASSERT_NE(
            health,
            nullptr
        );

        EXPECT_EQ(
            health->value,
            100
        );
    }
}


TEST(
    QueryTest,
    OptionalComponentCanBeRemovedAfterQueryConstruction
)
{
    ECS::World world;

    const auto entity =
        createPosition(world);

    world.add(
        entity,
        Health{
            .value = 100
        }
    );

    auto query =
        world.query<Position>()
            .optional<Health>()
            .build();

    for (
        const auto [position, health] :
        query
    )
    {
        static_cast<void>(position);

        ASSERT_NE(
            health,
            nullptr
        );
    }

    world.remove<Health>(
        entity
    );

    for (
        const auto [position, health] :
        query
    )
    {
        static_cast<void>(position);

        EXPECT_EQ(
            health,
            nullptr
        );
    }
}


TEST(
    QueryTest,
    OnlyLayerMatchesOnlyEntitiesInRequestedLayer
)
{
    ECS::World world;

    const auto gameplayLayer =
        world.layers().create(
            "Gameplay"
        );

    const auto uiLayer =
        world.layers().create(
            "UI"
        );

    const auto gameplay =
        createPosition(world);

    const auto ui =
        createPosition(world);

    world.setLayer(
        gameplay,
        gameplayLayer
    );

    world.setLayer(
        ui,
        uiLayer
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .onlyLayer(gameplayLayer)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.has<Position>(gameplay)
    );

    EXPECT_TRUE(
        world.has<Position>(ui)
    );
}


TEST(
    QueryTest,
    OnlyLayerExcludesEntitiesWithoutLayerAssignment
)
{
    ECS::World world;

    const auto layer =
        world.layers().create(
            "Gameplay"
        );

    createPosition(world);

    const auto assigned =
        createPosition(world);

    world.setLayer(
        assigned,
        layer
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .onlyLayer(layer)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    OnlyLayerReflectsLayerChangesAfterQueryConstruction
)
{
    ECS::World world;

    const auto firstLayer =
        world.layers().create(
            "First"
        );

    const auto secondLayer =
        world.layers().create(
            "Second"
        );

    const auto entity =
        createPosition(world);

    world.setLayer(
        entity,
        firstLayer
    );

    auto query =
        world.query<Position>()
            .onlyLayer(secondLayer)
            .build();

    std::size_t before = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++before;
    }

    EXPECT_EQ(
        before,
        0
    );

    world.setLayer(
        entity,
        secondLayer
    );

    std::size_t after = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++after;
    }

    EXPECT_EQ(
        after,
        1
    );
}


TEST(
    QueryTest,
    OnlySceneMatchesOnlyEntitiesInRequestedScene
)
{
    ECS::World world;

    const auto firstScene =
        world.scenes().create();

    const auto secondScene =
        world.scenes().create();

    const auto first =
        createPosition(world);

    const auto second =
        createPosition(world);

    world.setScene(
        first,
        firstScene
    );

    world.setScene(
        second,
        secondScene
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .onlyScene(firstScene)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    OnlySceneExcludesEntitiesWithoutSceneAssignment
)
{
    ECS::World world;

    const auto scene =
        world.scenes().create();

    createPosition(world);

    const auto assigned =
        createPosition(world);

    world.setScene(
        assigned,
        scene
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .onlyScene(scene)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    OnlySceneReflectsSceneChangesAfterQueryConstruction
)
{
    ECS::World world;

    const auto firstScene =
        world.scenes().create();

    const auto secondScene =
        world.scenes().create();

    const auto entity =
        createPosition(world);

    world.setScene(
        entity,
        firstScene
    );

    auto query =
        world.query<Position>()
            .onlyScene(secondScene)
            .build();

    std::size_t before = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++before;
    }

    EXPECT_EQ(
        before,
        0
    );

    world.setScene(
        entity,
        secondScene
    );

    std::size_t after = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++after;
    }

    EXPECT_EQ(
        after,
        1
    );
}


TEST(
    QueryTest,
    WithParentMatchesChildren
)
{
    ECS::World world;

    const auto parent =
        createPosition(world);

    const auto child =
        createPosition(world);

    const auto unrelated =
        createPosition(world);

    world.setParent(
        child,
        parent
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .withParent()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.parent(child).has_value()
    );

    EXPECT_FALSE(
        world.parent(parent).has_value()
    );

    EXPECT_FALSE(
        world.parent(unrelated).has_value()
    );
}


TEST(
    QueryTest,
    WithoutParentMatchesRootEntities
)
{
    ECS::World world;

    const auto parent =
        createPosition(world);

    const auto child =
        createPosition(world);

    const auto unrelated =
        createPosition(world);

    world.setParent(
        child,
        parent
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .withoutParent()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        2
    );

    EXPECT_TRUE(
        world.parent(parent) == std::nullopt
    );

    EXPECT_TRUE(
        world.parent(unrelated) == std::nullopt
    );
}


TEST(
    QueryTest,
    WithChildrenMatchesParents
)
{
    ECS::World world;

    const auto parent =
        createPosition(world);

    const auto child =
        createPosition(world);

    const auto unrelated =
        createPosition(world);

    world.setParent(
        child,
        parent
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .withChildren()
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.hasChildren(parent)
    );

    EXPECT_FALSE(
        world.hasChildren(child)
    );

    EXPECT_FALSE(
        world.hasChildren(unrelated)
    );
}


TEST(
    QueryTest,
    OnlyChildOfMatchesOnlyChildrenOfRequestedParent
)
{
    ECS::World world;

    const auto firstParent =
        createPosition(world);

    const auto secondParent =
        createPosition(world);

    const auto firstChild =
        createPosition(world);

    const auto secondChild =
        createPosition(world);

    const auto unrelated =
        createPosition(world);

    world.setParent(
        firstChild,
        firstParent
    );

    world.setParent(
        secondChild,
        secondParent
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .onlyChildOf(firstParent)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_TRUE(
        world.parent(firstChild) == firstParent
    );

    EXPECT_TRUE(
        world.parent(secondChild) == secondParent
    );

    EXPECT_FALSE(
        world.parent(unrelated).has_value()
    );
}


TEST(
    QueryTest,
    RelationshipQueriesReflectRelationshipChanges
)
{
    ECS::World world;

    const auto parent =
        createPosition(world);

    const auto child =
        createPosition(world);

    auto query =
        world.query<Position>()
            .withParent()
            .build();

    std::size_t before = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++before;
    }

    EXPECT_EQ(
        before,
        0
    );

    world.setParent(
        child,
        parent
    );

    std::size_t afterAttach = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++afterAttach;
    }

    EXPECT_EQ(
        afterAttach,
        1
    );

    world.detach(child);

    std::size_t afterDetach = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++afterDetach;
    }

    EXPECT_EQ(
        afterDetach,
        0
    );
}


TEST(
    QueryTest,
    RelationshipFiltersCanBeCombinedWithLayerFilters
)
{
    ECS::World world;

    const auto gameplay =
        world.layers().create(
            "Gameplay"
        );

    const auto ui =
        world.layers().create(
            "UI"
        );

    const auto parent =
        createPosition(world);

    const auto gameplayChild =
        createPosition(world);

    const auto uiChild =
        createPosition(world);

    world.setLayer(
        gameplayChild,
        gameplay
    );

    world.setLayer(
        uiChild,
        ui
    );

    world.setParent(
        gameplayChild,
        parent
    );

    world.setParent(
        uiChild,
        parent
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .withParent()
            .onlyLayer(gameplay)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    RelationshipFiltersCanBeCombinedWithSceneFilters
)
{
    ECS::World world;

    const auto firstScene =
        world.scenes().create();

    const auto secondScene =
        world.scenes().create();

    const auto parent =
        createPosition(world);

    const auto firstChild =
        createPosition(world);

    const auto secondChild =
        createPosition(world);

    world.setScene(
        firstChild,
        firstScene
    );

    world.setScene(
        secondChild,
        secondScene
    );

    world.setParent(
        firstChild,
        parent
    );

    world.setParent(
        secondChild,
        parent
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .withParent()
            .onlyScene(firstScene)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        1
    );
}


TEST(
    QueryTest,
    AllFiltersCanBeCombined
)
{
    ECS::World world;

    const auto gameplay =
        world.layers().create(
            "Gameplay"
        );

    const auto ui =
        world.layers().create(
            "UI"
        );

    const auto scene =
        world.scenes().create();

    const auto parent =
        createPosition(world);

    const auto matching =
        createPosition(world);

    const auto wrongLayer =
        createPosition(world);

    const auto wrongScene =
        createPosition(world);

    const auto noParent =
        createPosition(world);

    world.setLayer(
        matching,
        gameplay
    );

    world.setLayer(
        wrongLayer,
        ui
    );

    world.setLayer(
        wrongScene,
        gameplay
    );

    world.setLayer(
        noParent,
        gameplay
    );

    world.setScene(
        matching,
        scene
    );

    world.setScene(
        wrongLayer,
        scene
    );

    world.setScene(
        wrongScene,
        world.scenes().create()
    );

    world.setScene(
        noParent,
        scene
    );

    world.setParent(
        matching,
        parent
    );

    world.setParent(
        wrongLayer,
        parent
    );

    world.setParent(
        wrongScene,
        parent
    );

    std::size_t count = 0;

    for (
        const auto [position, health] :
        world.query<Position>()
            .optional<Health>()
            .withParent()
            .onlyLayer(gameplay)
            .onlyScene(scene)
            .build()
    )
    {
        static_cast<void>(position);

        ++count;

        EXPECT_EQ(
            health,
            nullptr
        );
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_FALSE(
        world.parent(noParent).has_value()
    );
}


}
