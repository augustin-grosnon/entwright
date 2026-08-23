#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <gtest/gtest.h>


namespace
{


struct Position
{
};


struct Velocity
{
};


struct Health
{
};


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
    DifferentRequiredComponentsCreateDifferentPlans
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

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    DifferentExcludedComponentsCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.excluded.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.excluded.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    DifferentOptionalComponentsCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.optional.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.optional.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    DifferentLayerFiltersCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.layer = 1;
    second.layer = 2;

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    DifferentSceneFiltersCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.scene =
        ECS::SceneHandle{
            0,
            1
        };

    second.scene =
        ECS::SceneHandle{
            1,
            1
        };

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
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

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    DifferentParentFiltersCreateDifferentPlans
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.relationship =
        ECS::QueryRelationshipFilter::OnlyChildOf;

    second.relationship =
        ECS::QueryRelationshipFilter::OnlyChildOf;

    first.parent =
        ECS::Entity{
            .id = 1,
            .generation = 0
        };

    second.parent =
        ECS::Entity{
            .id = 2,
            .generation = 0
        };

    EXPECT_NE(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    SameParentFilterReusesPlan
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    const ECS::Entity parent{
        .id = 42,
        .generation = 7
    };

    first.relationship =
        ECS::QueryRelationshipFilter::OnlyChildOf;

    second.relationship =
        ECS::QueryRelationshipFilter::OnlyChildOf;

    first.parent = parent;
    second.parent = parent;

    EXPECT_EQ(
        &cache.get(first),
        &cache.get(second)
    );
}


TEST(
    QueryCacheTest,
    PresenceOfLayerFilterChangesDefinition
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition unfiltered;
    ECS::QueryDefinition filtered;

    filtered.layer = 1;

    EXPECT_NE(
        &cache.get(unfiltered),
        &cache.get(filtered)
    );
}


TEST(
    QueryCacheTest,
    PresenceOfSceneFilterChangesDefinition
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition unfiltered;
    ECS::QueryDefinition filtered;

    filtered.scene =
        ECS::SceneHandle{
            1,
            1
        };

    EXPECT_NE(
        &cache.get(unfiltered),
        &cache.get(filtered)
    );
}


TEST(
    QueryCacheTest,
    PresenceOfOptionalComponentsChangesDefinition
)
{
    ECS::QueryCache cache;

    ECS::QueryDefinition withoutOptional;
    ECS::QueryDefinition withOptional;

    withOptional.optional.set(
        ECS::TypeRegistry::id<Health>()
    );

    EXPECT_NE(
        &cache.get(withoutOptional),
        &cache.get(withOptional)
    );
}


TEST(
    QueryCacheTest,
    CompleteEquivalentDefinitionReusesPlan
)
{
    ECS::QueryCache cache;

    const ECS::Entity parent{
        .id = 12,
        .generation = 4
    };

    const ECS::SceneHandle scene{
        3,
        9
    };

    ECS::QueryDefinition first;
    ECS::QueryDefinition second;

    first.required.set(
        ECS::TypeRegistry::id<Position>()
    );

    first.excluded.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    first.optional.set(
        ECS::TypeRegistry::id<Health>()
    );

    first.layer = 7;
    first.scene = scene;
    first.relationship =
        ECS::QueryRelationshipFilter::OnlyChildOf;
    first.parent = parent;

    second = first;

    EXPECT_EQ(
        &cache.get(first),
        &cache.get(second)
    );
}


}
