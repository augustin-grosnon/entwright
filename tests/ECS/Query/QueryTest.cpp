#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/World.hpp"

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


auto createPosition(
    ECS::World& world,
    float x,
    float y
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
    ECS::World& world,
    float x,
    float y,
    float vx,
    float vy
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

    world.add(
        entity,
        Velocity{
            .x = vx,
            .y = vy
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

    createPosition(
        world,
        1.0F,
        2.0F
    );

    createPosition(
        world,
        3.0F,
        4.0F
    );

    const auto unrelated =
        world.create();

    world.add(
        unrelated,
        Velocity{
            .x = 5.0F,
            .y = 6.0F
        }
    );

    std::vector<float> xValues;

    for (
        const auto [position] :
        world.query<Position>().build()
    )
    {
        xValues.push_back(
            position.x
        );
    }

    ASSERT_EQ(
        xValues.size(),
        2
    );

    EXPECT_NE(
        std::ranges::find(
            xValues,
            1.0F
        ),
        xValues.end()
    );

    EXPECT_NE(
        std::ranges::find(
            xValues,
            3.0F
        ),
        xValues.end()
    );
}


TEST(
    QueryTest,
    QueryProvidesComponentReferences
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
    MultiComponentQueryFindsEntitiesWithAllComponents
)
{
    ECS::World world;

    const auto matching =
        createPositionVelocity(
            world,
            1.0F,
            2.0F,
            3.0F,
            4.0F
        );

    const auto positionOnly =
        createPosition(
            world,
            5.0F,
            6.0F
        );

    const auto velocityOnly =
        world.create();

    world.add(
        velocityOnly,
        Velocity{
            .x = 7.0F,
            .y = 8.0F
        }
    );

    std::size_t count = 0;
    ECS::Entity found{};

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
        found = matching;
    }

    EXPECT_EQ(
        count,
        1
    );

    EXPECT_EQ(
        found,
        matching
    );

    EXPECT_NE(
        found,
        positionOnly
    );
}


TEST(
    QueryTest,
    ExcludedComponentIsNotMatched
)
{
    ECS::World world;

    const auto matching =
        createPosition(
            world,
            1.0F,
            2.0F
        );

    const auto excluded =
        createPositionVelocity(
            world,
            3.0F,
            4.0F,
            5.0F,
            6.0F
        );

    std::size_t count = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<Velocity>()
            .build()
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
        world.has<Position>(matching)
    );

    EXPECT_TRUE(
        world.has<Position>(excluded)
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
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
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

    const auto positionEntity =
        createPosition(
            world,
            1.0F,
            2.0F
        );

    const auto velocityEntity =
        world.create();

    world.add(
        velocityEntity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );

    EXPECT_TRUE(
        world.has<Position>(
            positionEntity
        )
    );

    EXPECT_TRUE(
        world.has<Velocity>(
            velocityEntity
        )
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

    createPositionVelocity(
        world,
        1.0F,
        2.0F,
        3.0F,
        4.0F
    );

    createPositionVelocity(
        world,
        5.0F,
        6.0F,
        7.0F,
        8.0F
    );

    createPositionVelocity(
        world,
        9.0F,
        10.0F,
        11.0F,
        12.0F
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
            1.0F,
            2.0F
        );

    const auto destroyed =
        createPosition(
            world,
            3.0F,
            4.0F
        );

    world.destroy(
        destroyed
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
            1.0F,
            2.0F
        );

    const auto second =
        createPosition(
            world,
            3.0F,
            4.0F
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
        world.create();

    world.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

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
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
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
            1.0F
        );

        EXPECT_FLOAT_EQ(
            velocity.x,
            3.0F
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
    ExcludedComponentCanBeAddedAfterQueryConstruction
)
{
    ECS::World world;

    const auto entity =
        createPosition(
            world,
            1.0F,
            2.0F
        );

    auto query =
        world.query<Position>()
            .exclude<Velocity>()
            .build();

    world.add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );

    std::size_t count = 0;

    for (
        const auto [position] :
        query
    )
    {
        static_cast<void>(position);

        ++count;
    }

    EXPECT_EQ(
        count,
        0
    );
}


TEST(
    QueryTest,
    QueryDefinitionWithDifferentExclusionsIsIndependent
)
{
    ECS::World world;

    const auto positionOnly =
        createPosition(
            world,
            1.0F,
            2.0F
        );

    const auto positionVelocity =
        createPositionVelocity(
            world,
            3.0F,
            4.0F,
            5.0F,
            6.0F
        );

    std::size_t withoutVelocity = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<Velocity>()
            .build()
    )
    {
        EXPECT_FLOAT_EQ(
            position.x,
            1.0F
        );

        ++withoutVelocity;
    }

    std::size_t withVelocity = 0;

    for (
        const auto [position] :
        world.query<Position>()
            .exclude<Health>()
            .build()
    )
    {
        static_cast<void>(position);

        ++withVelocity;
    }

    EXPECT_EQ(
        withoutVelocity,
        1
    );

    EXPECT_EQ(
        withVelocity,
        2
    );

    EXPECT_TRUE(
        world.has<Position>(
            positionOnly
        )
    );

    EXPECT_TRUE(
        world.has<Position>(
            positionVelocity
        )
    );
}


TEST(
    QueryPlanTest,
    RequiredComponentsMustBePresent
)
{
    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .layer = {},
            .scene = {},
            .parent = {},
        }
    };

    ECS::ComponentMask matching;

    matching.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        plan.matches(matching)
    );
}


TEST(
    QueryPlanTest,
    MissingRequiredComponentDoesNotMatch
)
{
    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .layer = {},
            .scene = {},
            .parent = {},
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_FALSE(
        plan.matches(signature)
    );
}


TEST(
    QueryPlanTest,
    ExcludedComponentPreventsMatch
)
{
    ECS::ComponentMask required;
    ECS::ComponentMask excluded;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    excluded.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = excluded,
            .layer = {},
            .scene = {},
            .parent = {},
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Position>()
    );

    signature.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_FALSE(
        plan.matches(signature)
    );
}


TEST(
    QueryPlanTest,
    AdditionalComponentsAreAllowed
)
{
    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .layer = {},
            .scene = {},
            .parent = {},
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Position>()
    );

    signature.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_TRUE(
        plan.matches(signature)
    );
}


TEST(
    QueryCacheTest,
    EquivalentDefinitionsReusePlan
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.required.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.required.set(
        ECS::TypeRegistry::id<Position>()
    );

    auto& firstPlan =
        cache.get(first);

    auto& secondPlan =
        cache.get(second);

    EXPECT_EQ(
        &firstPlan,
        &secondPlan
    );
}


TEST(
    QueryCacheTest,
    DifferentDefinitionsCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.required.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.required.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    auto& firstPlan =
        cache.get(first);

    auto& secondPlan =
        cache.get(second);

    EXPECT_NE(
        &firstPlan,
        &secondPlan
    );
}


TEST(
    QueryCacheTest,
    DifferentLayerFiltersCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    const ECS::LayerID firstLayer = 1;
    const ECS::LayerID secondLayer = 2;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.layer = firstLayer;
    second.layer = secondLayer;

    auto& firstPlan =
        cache.get(first);

    auto& secondPlan =
        cache.get(second);

    EXPECT_NE(
        &firstPlan,
        &secondPlan
    );
}


TEST(
    QueryCacheTest,
    DifferentSceneFiltersCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    const ECS::SceneHandle first{
        0,
        1
    };

    const ECS::SceneHandle second{
        1,
        1
    };

    ECS::QueryDefinition firstDefinition;
    ECS::QueryDefinition secondDefinition;

    firstDefinition.scene = first;
    secondDefinition.scene = second;

    auto& firstPlan =
        cache.get(firstDefinition);

    auto& secondPlan =
        cache.get(secondDefinition);

    EXPECT_NE(
        &firstPlan,
        &secondPlan
    );
}


TEST(
    QueryCacheTest,
    DifferentRelationshipFiltersCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.relationship =
        ECS::QueryRelationshipFilter::WithParent;

    second.relationship =
        ECS::QueryRelationshipFilter::WithoutParent;

    auto& firstPlan =
        cache.get(first);

    auto& secondPlan =
        cache.get(second);

    EXPECT_NE(
        &firstPlan,
        &secondPlan
    );
}


}
